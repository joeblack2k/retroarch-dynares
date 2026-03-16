/* Public entry points for the RGB-Pi DynaRes compatibility module.
 *
 * The module is intentionally tiny:
 * - apply at video init
 * - re-evaluate on RETRO_ENVIRONMENT_SET_GEOMETRY
 * - clear state on video shutdown
 */
#ifndef __VIDEO_DYNARES_COMPAT_H
#define __VIDEO_DYNARES_COMPAT_H

#include <boolean.h>
#include <libretro.h>

void video_dynares_compat_apply(void);
bool video_dynares_compat_on_geometry(const struct retro_game_geometry *geom);
void video_dynares_compat_on_uninit(void);

#endif
