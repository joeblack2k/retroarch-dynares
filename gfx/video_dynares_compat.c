/* Lightweight RGB-Pi DynaRes compatibility layer for RA 1.22.x.
 *
 * The original RGB-Pi software stack exposed a launcher-facing "DynaRes"
 * contract, but the vendor did not publish the corresponding RetroArch source.
 * This module is therefore a compatibility reconstruction:
 *
 * - keep the dynares_* and rgbpi_restrict_ui config keys accepted by RetroArch
 * - disable Switchres while this compatibility layer is active
 * - drive fullscreen geometry from launcher-provided dynares_* values
 * - keep RGB-Pi style CRT defaults stable across startup and core geometry changes
 */

#include <string/stdstring.h>

#include "video_driver.h"
#include "../configuration.h"
#include "../verbosity.h"

static unsigned dynares_last_fullscreen_x;
static unsigned dynares_last_fullscreen_y;

static bool dynares_enabled(const settings_t *settings)
{
   const char *mode = settings->arrays.dynares_mode;

   if (string_is_empty(mode))
      return false;

   return !string_is_equal_noncase(mode, "off");
}

static unsigned dynares_target_width(const settings_t *settings,
      const struct retro_game_geometry *geom)
{
   const char *mode = settings->arrays.dynares_mode;

   /* "native" keeps the core's own base width, which is useful for debugging
    * and for experiments that want to stay close to the original geometry. */
   if (string_is_equal_noncase(mode, "native"))
      return geom ? geom->base_width : 320;

   /* "custom" is reserved for launcher-controlled wide desktop backends. */
   if (string_is_equal_noncase(mode, "custom"))
      return 1920;

   /* "superx" is the RGB-Pi style default: use a stable wide internal width
    * and let the CRT path handle the final presentation. */
   return 2624;
}

static unsigned dynares_target_height(const settings_t *settings,
      const struct retro_game_geometry *geom)
{
   unsigned base_height = geom ? geom->base_height : 240;

   /* Handheld systems often use very short framebuffers. RGB-Pi traditionally
    * expands them to a full 240-line path for easier CRT presentation. */
   if (settings->bools.dynares_handheld_full && base_height <= 160)
      return 240;
   if (base_height <= 224)
      return 224;

   return 240;
}

static void dynares_apply_ui_restrictions(settings_t *settings)
{
   if (!settings->bools.rgbpi_restrict_ui)
      return;

   /* RGB-Pi launchers intentionally hide advanced menus so end users do not
    * accidentally break the CRT-tuned appliance-like setup. */
   settings->bools.menu_show_advanced_settings = false;
   settings->bools.menu_show_online_updater    = false;
   settings->bools.settings_show_drivers       = false;
   settings->bools.settings_show_saving        = false;
   settings->bools.settings_show_logging       = false;
   settings->bools.settings_show_file_browser  = false;
   settings->bools.settings_show_recording     = false;
   settings->bools.settings_show_onscreen_display = false;
   settings->bools.settings_show_network       = false;
   settings->bools.settings_show_directory     = false;
}

static bool dynares_apply_internal(settings_t *settings,
      const struct retro_game_geometry *geom)
{
   unsigned target_x = 0;
   unsigned target_y = 0;
   bool changed      = false;

   if (!dynares_enabled(settings))
      return false;

   target_x = dynares_target_width(settings, geom);
   target_y = dynares_target_height(settings, geom);

   if (settings->uints.video_fullscreen_x != target_x)
   {
      settings->uints.video_fullscreen_x = target_x;
      changed = true;
   }
   if (settings->uints.video_fullscreen_y != target_y)
   {
      settings->uints.video_fullscreen_y = target_y;
      changed = true;
   }

   /* DynaRes path: keep Switchres disabled and drive geometry directly from
    * the launcher contract. This avoids fighting two CRT policy layers. */
   settings->uints.crt_switch_resolution             = 0;
   settings->bools.crt_switch_custom_refresh_enable  = false;
   settings->bools.crt_switch_hires_menu             = false;

   /* Stable CRT defaults for RGB-Pi style launchers. These values were chosen
    * to minimize surprise on 15 kHz television sets. */
   settings->bools.video_fullscreen                  = true;
   settings->bools.video_vsync                       = true;
   settings->bools.video_threaded                    = false;
   settings->bools.video_frame_delay_auto            = false;
   settings->uints.run_ahead_frames                  = 0;
   settings->bools.run_ahead_secondary_instance      = false;
   settings->bools.video_force_aspect                = true;
   settings->bools.video_aspect_ratio_auto           = false;
   settings->floats.video_aspect_ratio               = 4.0f / 3.0f;

   dynares_apply_ui_restrictions(settings);

   /* Optional logging is useful when validating live geometry transitions,
    * for example when a core changes resolution after boot or at menu entry. */
   if (settings->bools.dynares_video_info &&
       (changed ||
        (dynares_last_fullscreen_x != target_x) ||
        (dynares_last_fullscreen_y != target_y)))
   {
      RARCH_LOG("[DynaResCompat] Mode=%s CRT=%s -> %ux%u\n",
            settings->arrays.dynares_mode,
            settings->arrays.dynares_crt_type,
            target_x, target_y);
   }

   dynares_last_fullscreen_x = target_x;
   dynares_last_fullscreen_y = target_y;
   return changed;
}

void video_dynares_compat_apply(void)
{
   settings_t *settings                 = config_get_ptr();
   const struct retro_game_geometry *geom = NULL;
   video_driver_state_t *video_st       = video_state_get_ptr();

   /* Startup hook: apply launcher policy before the video driver finalizes
    * its initial geometry assumptions. */
   if (!settings || !video_st)
      return;

   geom = &video_st->av_info.geometry;
   (void)dynares_apply_internal(settings, geom);
}

bool video_dynares_compat_on_geometry(const struct retro_game_geometry *geom)
{
   settings_t *settings = config_get_ptr();

   /* Runtime hook: cores can change geometry after boot. Returning "true"
    * asks the caller to reinitialize the video driver with new dimensions. */
   if (!settings)
      return false;

   return dynares_apply_internal(settings, geom);
}

void video_dynares_compat_on_uninit(void)
{
   dynares_last_fullscreen_x = 0;
   dynares_last_fullscreen_y = 0;
}
