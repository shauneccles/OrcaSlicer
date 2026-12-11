#include "CameraOps.hpp"

#include "Outcome.hpp"

#include "slic3r/GUI/CameraPopup.hpp"
#include "slic3r/GUI/GUI_App.hpp"
#include "slic3r/GUI/I18N.hpp"
#include "slic3r/GUI/Monitor.hpp"
#include "slic3r/GUI/StatusPanel.hpp"

#include "libslic3r/AppConfig.hpp"

#include <boost/algorithm/string/trim.hpp>

#include <cassert>
#include <optional>
#include <string>

#include <wx/thread.h>

namespace Slic3r { namespace GUI { namespace Ops {

CameraSource camera_source(const AppConfig& config)
{
    CameraSource source;
    source.url     = config.get("camera", "custom_source");
    source.enabled = !source.url.empty() && config.get("camera", "enable_custom_source") == "true";
    return source;
}

Outcome<CameraSource> store_camera_source(AppConfig& config, const CameraSourceChange& change, bool supported)
{
    if (!change.url && !change.enabled)
        return Refusal{RefusalKind::Precondition, "nothing_to_set", L("Give the camera source's URL, whether it is enabled, or both.")};
    if (!supported)
        return Refusal{RefusalKind::Precondition, "camera_source_unsupported",
                       L("The custom camera source is offered only for printers of the Bambu Lab printer agent.")};

    std::optional<std::string> url;
    if (change.url)
        url = boost::algorithm::trim_copy(*change.url);
    const std::string shown = url ? *url : boost::algorithm::trim_copy(config.get("camera", "custom_source"));
    if (change.enabled.value_or(false) && shown.empty())
        return Refusal{RefusalKind::Precondition, "no_camera_url", L("Enter the camera stream URL before enabling the custom camera source.")};

    if (url)
        config.set("camera", "custom_source", *url);
    if (change.enabled)
        config.set("camera", "enable_custom_source", *change.enabled);
    return camera_source(config);
}

Outcome<CameraSource> set_camera_source(const CameraSourceChange& change)
{
    assert(wxThread::IsMain());
    const Outcome<CameraSource> stored = store_camera_source(*wxGetApp().app_config, change, CameraPopup::custom_source_supported());
    if (!stored)
        return stored;
    if (MonitorPanel* monitor = MonitorPanel::if_built())
        monitor->get_status_panel()->apply_custom_camera_source(CameraPopup::custom_source_url());
    return stored;
}

}}} // namespace Slic3r::GUI::Ops
