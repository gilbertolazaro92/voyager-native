#138 — S0 ordinary exterior, source0.138.0 / guide1.7.37 PARTIAL

## Boundary and actual consumer

`JourneyHost::draw` consumes the real `StationExpedition → Session → Visit`, without stepping or writing it. Hold/capture/release use a procedural S0 hull, off-left sun/corona/dither/nebula/stars, six paired approach beacons, crane beacon and existing articulated Alondra raster. Progress comes exclusively from Visit's timer: capture p=progress, release p=1−progress, hold p=0. Trajectory/scale/bob and port attitude follow yard_scene/live_motion137. Near p>.84, a smooth sky overlay and alpha-faded existing technical D0 deck reproduce the two-camera transition; deckApproach repositions the arriving/departing vessel there. Berth/walk/board/exit retain their existing dock pose, doors, player, fixtures and services. A dark station HUD badge preserves text contrast over the new sun. This is NOT the original interior deck artwork.

`journey_station_art.hpp` owns raster values only; RNG is independently seeded and local. `journey_station_gl.hpp` owns two host/context-local POT textures (sky1024×512, hull512×256, ~2.5MiB RGBA total). It remembers only the last seed+hull descriptor, not Visit/world pointers; descriptors replace those two allocations. No per-frame upload, shader, FBO, browser or JS runtime. GL texturing/binding are retired before the existing rectangle batch/HUD. Textures destruct while caller's context is alive. Pause/focus/panel freeze via existing owner fences; reload regenerates poses from the restored timer and can reuse a same-station raster cache. Presentation is not serialized.

No changes to shared owners, commands, costs, equipment, inventory, persistence, formats or star profiles. Normal S0 remains included. `ensure` rejects fortress/F0 before cache changes; hostile planets/waves/F0 remain deferred per user. No NPC radio traffic is fabricated.

## Independent original137 evidence

Plan `rounds/000138-station.json` was written before product changes. `reference/station137-source138/` retains unchanged original package.json + yard_hull/yard_scene/live_motion/util. Hashes are checked against migration inventory126. `tools/oracle-station138.cjs` extracts original functions verbatim into a QA-only VM and supplies only a fillRect/ImageData canvas adapter and an uninstalled-font drawText stub; it never reads native output. It writes fresh destinations and cannot overwrite a corpus.

- 20 hull/sky variants: five seeds including0/UINT32_MAX, four hull parameter sets. All280×150 hull geometry pixels (font S0 excluded), all674×445 sky RGBA via FNV32; an additional full1,199,720-byte sky sample is compared byte-for-byte, including clamped-array rounding, stars and seeded RNG.
- 108 poses ×16 fields: four viewport sizes, three stages, nine progress boundaries, original double-ease trajectory, tilt/gear/compression/RCS/engine/lights and deckApproach.
- Native uses the existing installed bitmap UI font for S0. That label is drawn after geometry hashing; its font pixels are explicitly not claimed by this oracle. Whole browser Canvas blending/rotation/NPCs/yardWorld are not covered.

## Proportional acceptance

CPU asserts geometry/celestial pixels, all pose fields, complete original rows, invalid raster limits and unchanged Visit snapshots. Real SDL/OpenGL1.4 under Mesa/Xvfb asserts actual physical boarding/ascent/transit/arrival → hold/capture/berth/ramp walk/service/back/board/release, second capture via mapped virtualA, hotplug-held rejection, pause/focus/panel fences, repeated redraw/full-owner equality, letterbox resizing, F5/UIreload during hold/capture/release, and exact new-Host load. Full owner/disk equality is separate from world-pixel equality: the latter excludes lower notice/HUD text legitimately changed by reload. Direct GL checks POT/nearest dimensions, uploaded rows vs independently tested CPU rasters, constant two-texture reuse/replacement, F0 rejection and destruction. Evidence captures hold/capture/crossfade/berth/service/release are inspected. Regression84 checks real audio and S0 consumer; book114 and local118 retain affected HUD/GL/navigation coverage. Humo repeats real load/F5/reload through maneuvers.

No shared-owner/economy/codec change: no automatic full matrix/i686/sanitizers or dual playable rebuild. App main, AtomN270/GMA950/FPS/real audio/physical controller, full137 parity, original interiors, K/A galactic profiles and Web-save compatibility are NOT tested/claimed. No ZIP/Drive/playable is created for this ordinary round.
