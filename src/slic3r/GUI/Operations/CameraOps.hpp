#pragma once

#include "Outcome.hpp"

#include <optional>
#include <string>

namespace Slic3r {
class AppConfig;
}

// The Device tab's custom camera source: the URL the camera settings popup stores in the app configuration's `camera`
// section (`custom_source`, `enable_custom_source`) and the Enable/Disable button that switches the tab to it. The popup's
// button and printer_camera_set store through store_camera_source(), so they cannot differ.
namespace Slic3r { namespace GUI { namespace Ops {

// The custom camera source as the popup shows it.
struct CameraSource
{
    std::string url;             // as stored; empty where none is
    bool        enabled = false; // a URL is stored and the source is enabled: the button reads Disable
};

// What `config` stores of the custom camera source.
CameraSource camera_source(const AppConfig& config);

// What a call changes: the URL, whether the source is enabled, or both; whatever is left out stays as stored.
struct CameraSourceChange
{
    std::optional<std::string> url;
    std::optional<bool>        enabled;
};

// Stores `change` in `config` as the popup's button does: the URL trimmed, and the flag as given. `supported` is
// CameraPopup::custom_source_supported(). Returns what `config` stores afterwards. Not saved, as the popup does not.
// Refuses, storing nothing: nothing_to_set (no URL and no flag), camera_source_unsupported (`supported` is false: the
// popup hides the field then), no_camera_url (enabled with no URL given or stored: the popup ignores that click).
Outcome<CameraSource> store_camera_source(AppConfig& config, const CameraSourceChange& change, bool supported);

// Stores `change` in the app configuration (store_camera_source()), then has the Device tab show the source, as the popup's
// button does through StatusPanel::on_camera_source_change: the tab built later applies the stored source itself. UI
// thread.
// Refuses: what store_camera_source() refuses.
Outcome<CameraSource> set_camera_source(const CameraSourceChange& change);

}}} // namespace Slic3r::GUI::Ops
