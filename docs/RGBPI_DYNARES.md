# RGB-Pi DynaRes Compatibility

## What this is

This repository contains a RetroArch source snapshot with a small compatibility
layer for the proprietary RGB-Pi "DynaRes" launcher contract.

The original RGB-Pi project shipped a modified RetroArch binary but did not
publish the corresponding source code. This repository documents and preserves a
reconstruction of the launcher-facing behavior required to keep RGB-Pi style
configurations working on a modern RetroArch 1.22.x codebase.

## What was added

The compatibility work consists of five concrete integration points:

1. New config keys in `configuration.c` and `configuration.h`
2. A dedicated module:
   - `gfx/video_dynares_compat.c`
   - `gfx/video_dynares_compat.h`
3. Startup hook in `gfx/video_driver.c`
4. Runtime geometry hook in `runloop.c`
5. Object registration in `Makefile.common`

## The supported RGB-Pi keys

### String keys

- `dynares_mode`
- `dynares_crt_type`

### Boolean keys

- `dynares_video_info`
- `dynares_flicker_reduction`
- `dynares_handheld_full`
- `dynares_fast_mode`
- `rgbpi_restrict_ui`

## What each key means in this reconstruction

### `dynares_mode`

Primary operating mode for the compatibility layer.

Recognized values:
- `off`
- `native`
- `custom`
- `superx` (default)

Current behavior:
- `off`: compatibility layer is inactive
- `native`: use the core base width directly
- `custom`: force a wide desktop-style width (`1920`)
- `superx`: use the RGB-Pi-style wide internal width (`2624`)

### `dynares_crt_type`

String metadata preserved from RGB-Pi launcher configs.

Current use:
- logging / documentation
- compatibility with existing launcher-generated configs

Current implementation does not yet branch behavior deeply on CRT type. The
field is preserved so future work can add per-CRT policies without breaking the
launcher contract.

### `dynares_video_info`

If enabled, the compatibility layer logs effective output choices whenever the
geometry changes.

Useful for:
- debugging mode transitions
- validating geometry changes from cores
- capturing launcher behavior during porting

### `dynares_flicker_reduction`

Currently preserved as a compatibility key, but not deeply implemented in the
video policy yet.

Rationale:
- RGB-Pi configs expect this key to exist
- future work can attach interlace or filtering policy to it

### `dynares_handheld_full`

If enabled, handheld-height content (`<= 160` lines) is expanded to a 240-line
target path. This matches the common RGB-Pi behavior of filling more of the CRT
without rewriting the underlying content dimensions.

### `dynares_fast_mode`

Currently preserved as a compatibility key, but not deeply implemented beyond
future-proofing the contract.

Potential future uses:
- reducing video reinit work
- skipping expensive timing transitions
- selecting simpler heuristics during core geometry changes

### `rgbpi_restrict_ui`

If enabled, advanced RetroArch menu sections are hidden to keep the system in an
appliance-like state. This mirrors the original RGB-Pi philosophy of exposing a
curated UI rather than the full RetroArch surface.

## How the compatibility layer works

## 1. Startup

`video_dynares_compat_apply()` runs during video initialization.

It:
- checks whether DynaRes is enabled
- computes target fullscreen width/height
- disables Switchres while DynaRes compatibility is active
- applies stable RGB-Pi CRT defaults
- optionally hides advanced UI sections

## 2. Runtime geometry changes

When a core reports `RETRO_ENVIRONMENT_SET_GEOMETRY`, the runloop calls
`video_dynares_compat_on_geometry()`.

If the compatibility layer changes effective output dimensions, RetroArch forces
a video reinitialization so the new fullscreen geometry takes effect.

This is the mechanism that allows content-driven geometry changes to propagate
through the compatibility layer.

## 3. Shutdown

`video_dynares_compat_on_uninit()` clears the small amount of tracked state so
subsequent launches start cleanly.

## Why Switchres is disabled here

This reconstruction intentionally disables Switchres while the DynaRes layer is
active.

Reason:
- the goal of this patch set is launcher compatibility first
- if both layers try to impose CRT policy at the same time, they can fight each
  other
- disabling Switchres keeps the behavior deterministic while preserving the
  old RGB-Pi configuration contract

This is a design tradeoff, not a claim that Switchres is bad. Upstream
Switchres remains the better long-term CRT solution when a launcher is designed
around it from the beginning.

## Known limitations

- This is not the original vendor source release.
- `dynares_crt_type` is preserved but currently underused.
- `dynares_flicker_reduction` and `dynares_fast_mode` are accepted but not yet
  translated into a rich policy engine.
- The geometry logic is intentionally conservative and focused on keeping a
  known RGB-Pi workflow alive.

## Files to inspect first

- `gfx/video_dynares_compat.c`
- `gfx/video_dynares_compat.h`
- `configuration.c`
- `configuration.h`
- `gfx/video_driver.c`
- `runloop.c`
- `Makefile.common`
