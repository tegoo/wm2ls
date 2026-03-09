// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/NonBlockingPipe.hpp>
#include <wm2ls/xclient/XClient.hpp>

#include <cstdint>
#include <deque>
#include <format>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

extern "C" {
#include <xcb/xcb.h>
#include <xcb/xfixes.h>

#pragma push_macro("explicit")
#define explicit explicit_ // NOLINT(clang-diagnostic-keyword-macro)
#include <xcb/xkb.h>
#pragma pop_macro("explicit")

#include <xcb/xproto.h>

#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
}

namespace {

template <typename T> auto xcb_call(T *ptr)
{
    return std::unique_ptr<T, decltype(&free)>(ptr, free);
}

class XClient : public wm2ls::xsg::XClient {
  public:
    XClient() : connection{xcb_connect(nullptr, nullptr), xcb_disconnect}
    {
        if (xcb_connection_has_error(connection.get())) {
            throw std::runtime_error("failed to connect to display server");
        }

        event_thread.emplace([connection = this->connection.get(),
                              fd = this->event_pipe.getWriteFd(), &mx = this->mx_events,
                              &events = this->events]() {
            while (true) {
                auto notification = uint8_t{0};

                auto event = xcb_call(xcb_wait_for_event(connection));

                if (!event) {
                    notification = 1;
                    ::write(fd, &notification, 1);
                    return;
                }

                {
                    std::lock_guard lock(mx);
                    events.push_back(std::move(event));
                    ::write(fd, &notification, 1);
                }
            }
        });
    }

    ~XClient() // todo: if constructor fails, it is not executed. what do we do with a running
               // thread? It actually might not run, but shell we nverthelles not start it from the
               // constructor
    {
        ::shutdown(xcb_get_file_descriptor(connection.get()), SHUT_RD);
        if (event_thread) {
            event_thread->join();
        }
    }

    auto requestXfixesVersion() -> void override
    {
        const auto cookie = xcb_xfixes_query_version(connection.get(), XCB_XFIXES_MAJOR_VERSION,
                                                     XCB_XFIXES_MINOR_VERSION);
        const auto reply = xcb_call(xcb_xfixes_query_version_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error("Failed to query xfixes version");
        }
    }

    auto findAtom(const std::string &name) -> xcb_atom_t override
    {
        const auto cookie = xcb_intern_atom(connection.get(), 1, name.size(), name.c_str());
        const auto reply = xcb_call(xcb_intern_atom_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error(std::format("Failed to find atom \"{}\"", name));
        }
        if (reply->atom == XCB_ATOM_NONE) {
            throw std::runtime_error(std::format("Atom \"{}\" does not exist", name));
        }
        return reply->atom;
    }

    auto getScreensRootWindows() -> std::vector<xcb_window_t> override
    {
        auto result = std::vector<xcb_window_t>{};
        // data is owned by connection, setup & it should not be freed
        auto it = xcb_setup_roots_iterator(xcb_get_setup(connection.get()));
        while (it.rem) {
            result.push_back(it.data->root);
            xcb_screen_next(&it);
        }
        return result;
    }

    auto selectSelectionInput(xcb_window_t window, xcb_atom_t selection) -> void override
    {
        constexpr auto mask =
            (unsigned int)XCB_XFIXES_SELECTION_EVENT_MASK_SET_SELECTION_OWNER |
            (unsigned int)XCB_XFIXES_SELECTION_EVENT_MASK_SELECTION_WINDOW_DESTROY |
            (unsigned int)XCB_XFIXES_SELECTION_EVENT_MASK_SELECTION_CLIENT_CLOSE;
        const auto cookie =
            xcb_xfixes_select_selection_input_checked(connection.get(), window, selection, mask);
        const auto error = xcb_call(xcb_request_check(connection.get(), cookie));
        if (error) {
            throw std::runtime_error(
                std::format("Failed to select selection input for selection atom {}", selection));
        }
    }

    auto getSelectionOwner(xcb_atom_t selection) -> xcb_window_t override
    {
        const auto cookie = xcb_get_selection_owner(connection.get(), selection);
        const auto reply = xcb_call(xcb_get_selection_owner_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error(
                std::format("Failed to get selection owner for selection atom {}", selection));
        }
        return reply->owner;
    }

    auto resetSelectionOwner(xcb_atom_t selection) -> void override
    {
        const auto cookie = xcb_set_selection_owner_checked(connection.get(), XCB_NONE, selection,
                                                            XCB_CURRENT_TIME);
        const auto error = xcb_call(xcb_request_check(connection.get(), cookie));
        if (error) {
            throw std::runtime_error(
                std::format("Failed to reset selection owner for selection atom {}", selection));
        }
    }

    auto pollForEvent() -> std::unique_ptr<xcb_generic_event_t, decltype(&free)> override
    {
        uint8_t notification;
        if ((::read(event_pipe.getReadFd(), &notification, 1) == 1) && notification == 1) {
            throw std::runtime_error("error in event listener thread");
        }

        auto event = std::unique_ptr<xcb_generic_event_t, decltype(&free)>(nullptr, &::free);

        {
            auto lock = std::lock_guard(mx_events);
            if (!events.empty()) {
                event = std::move(events.front());
                events.pop_front();
            }
        }

        if (event && event->response_type == 0) {
            throw std::runtime_error("error polling for X event");
        }

        return event;
    }

    /* XKB */

    auto useXkbExtension() -> void override
    {
        const auto cookie =
            xcb_xkb_use_extension(connection.get(), XCB_XKB_MAJOR_VERSION, XCB_XKB_MINOR_VERSION);
        const auto reply = xcb_call(xcb_xkb_use_extension_reply(connection.get(), cookie, NULL));

        if (!reply) {
            throw std::runtime_error("Failed to use XKB extension");
        }

        if (!reply->supported) {
            throw std::runtime_error("XKB extension is not supported");
        }
    }

    auto getXkbEventCode() -> uint8_t override
    {
        // The result must not be freed.
        const auto reply = xcb_get_extension_data(connection.get(), &xcb_xkb_id);
        if (!reply) {
            throw std::runtime_error("Failed to get XKB extension data");
        }
        return reply->first_event;
    }

    auto selectXkbEvents() -> void override
    {
        constexpr uint16_t affect_which = (uint16_t)XCB_XKB_EVENT_TYPE_NEW_KEYBOARD_NOTIFY |
                                          (uint16_t)XCB_XKB_EVENT_TYPE_STATE_NOTIFY;
        constexpr uint16_t clear = 0x0;
        constexpr uint16_t select_all = XCB_XKB_EVENT_TYPE_NEW_KEYBOARD_NOTIFY;
        constexpr xcb_xkb_select_events_details_t details = []() {
            xcb_xkb_select_events_details_t d{};
            d.affectState = XCB_XKB_STATE_PART_GROUP_STATE;
            d.stateDetails = XCB_XKB_STATE_PART_GROUP_STATE;
            return d;
        }();
        constexpr xcb_xkb_device_spec_t device_spec = XCB_XKB_ID_USE_CORE_KBD;
        constexpr uint16_t affect_map = 0x0;
        constexpr uint16_t map = 0x0;

        auto details_buf = std::unique_ptr<void, decltype(&free)>(nullptr, &free);
        void *details_buf_raw = nullptr;
        if (xcb_xkb_select_events_details_serialize(&details_buf_raw, affect_which, clear,
                                                    select_all, &details)) {
            std::runtime_error("Failed to serialize XKB events details");
        }
        details_buf.reset(details_buf_raw);

        const auto cookie =
            xcb_xkb_select_events_checked(connection.get(), device_spec, affect_which, clear,
                                          select_all, affect_map, map, details_buf.get());
        const auto error = xcb_call(xcb_request_check(connection.get(), cookie));

        if (error) {
            throw std::runtime_error("Failed to select XKB events");
        }
    }

    auto getCurrentXkbGroup() -> uint8_t override
    {
        const auto cookie = xcb_xkb_get_state(connection.get(), XCB_XKB_ID_USE_CORE_KBD);
        const auto reply = xcb_call(xcb_xkb_get_state_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error("Failed to get current XKB group");
        }
        return reply->group;
    }

    auto getXkbGroupName(uint8_t group) -> std::string override
    {
        const auto cookie = xcb_xkb_get_names(connection.get(), XCB_XKB_ID_USE_CORE_KBD,
                                              XCB_XKB_NAME_DETAIL_GROUP_NAMES);
        const auto reply = xcb_call(xcb_xkb_get_names_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error("Failed to get XKB names");
        }

        xcb_xkb_get_names_value_list_t list;
        if (xcb_xkb_get_names_value_list_unpack(
                xcb_xkb_get_names_value_list(reply.get()), reply->nTypes, reply->indicators,
                reply->virtualMods, reply->groupNames, reply->nKeys, reply->nKeyAliases,
                reply->nRadioGroups, reply->which, &list) <= 0) {
            throw std::runtime_error("Failed to unpack XKB names value list");
        }

        const auto groups = xcb_xkb_get_names_value_list_groups(&list);

        if (group >= xcb_xkb_get_names_value_list_groups_length(reply.get(), &list)) {
            throw std::runtime_error("Group index is out of bounds of groups names list");
        }

        return getAtomName(groups[group]);
    }

    auto getAtomName(xcb_atom_t atom) -> std::string override
    {
        const auto cookie = xcb_get_atom_name(connection.get(), atom);
        const auto reply = xcb_call(xcb_get_atom_name_reply(connection.get(), cookie, NULL));
        if (!reply) {
            throw std::runtime_error("Failed to get atom name");
        }
        return std::string(xcb_get_atom_name_name(reply.get()));
    }

    auto getFd() -> int override { return event_pipe.getReadFd(); }

  private:
    const wm2ls::utils::NonBlockingPipe event_pipe;
    std::unique_ptr<xcb_connection_t, decltype(&xcb_disconnect)> connection;
    std::mutex mx_events;
    std::deque<std::unique_ptr<xcb_generic_event_t, decltype(&free)>> events;
    std::optional<std::thread> event_thread;
};

} // namespace

namespace wm2ls::xsg {

auto createXClient() -> std::unique_ptr<XClient> { return std::make_unique<::XClient>(); }

} // namespace wm2ls::xsg
