# Ultra-Ray Engine

Ultra-Ray is a merged engine build for S.T.A.L.K.E.R. Anomaly 1.5.3 and [G.A.M.M.A.](https://github.com/Grokitach/Stalker_GAMMA).
It replaces the game's exes and leaves your modlist as it is. It puts three engine lineages into one build: the current
Modded Exes MT-TEST base, all of neXt-Ray (DX12, DLSS/FSR/XeSS, texture streaming, gamepad, performance work), and
brodrigz's upscaler-adjacent fixes — plus NVIDIA Reflex and a 64-bit LuaJIT 2.1.

Mods that work with GAMMA work with Ultra-Ray; mods that ship their own exes (xrRazom co-op, for example) do not.
**Saves made on other engine builds do not load — see the warning below.**

## What's inside

- **The base: Modded Exes MT-TEST 2026.11.27** — [themrdemonized/xray-monolith](https://github.com/themrdemonized/xray-monolith),
  branch `all-in-one-vs2022-wpo-mt`, commit [`707ca768`](https://github.com/themrdemonized/xray-monolith/commit/707ca7680f38ef7aba11b311946ccd39de1f797a),
  the latest MT-TEST foundation. Everything Modded Exes has is here. (neXt-Ray's old builds forked from MT-TEST 2026.5.15,
  the engine of GAMMA 0.9.5; this build moves the fork point forward.)
- **[neXt-Ray](https://github.com/Ozicom23/next-ray-engine) (by Ozicom23), fully merged:**
  - the **DirectX 12 renderer** as the main renderer (HDR included), **DX11 kept** for older PCs;
  - the upscaling suite: **NVIDIA DLSS 4** (SDK v310.9.16), **AMD FSR 3.1.5**, **Intel XeSS** (DX12), and **FSR/XeSS frame
    generation**;
  - **texture streaming** (`r4_tex_stream`), **HDR output and scene highlights**;
  - the **performance overlay** (`perf_overlay`), **gamepad support** (XInput, DualSense/DS4, gyro), **faster level
    transitions and loading** (fade to black, no loading screen), **level preload**, the **remote console**, and the
    `g_stats_gather_timers` / `stat_cpu_passes` / `stat_frame_pacing` statistics.
- **brodrigz's 1.0.3 upscaler-adjacent work, ported** — what kills upscaling artifacts in Screen Space Shaders (SSS) and
  Atmospherics (Atmos): volumetric lights after the upscaler (`r4_upscaler_vol_late`), particles and laser beams after
  the upscaler (`r4_upscaler_fx_late`), the screen-space sunshaft mask blended over time (`r4_upscaler_sunshaft_smooth`),
  motion vectors fixed for rigid dynamic meshes, and the SSFX AO/IL resolution divisor clamped to what the shader sees.
  His mod-shader compatibility pack is included in `extras/upscaler_shader_pack` (from m1RAGE5's original DLSS-FSR3
  compat patch), adapted to this engine's constants (`upscaler_params`, `upscaler_temporal_jitter`, `ssfx_upscaling`).
- **NVIDIA Reflex** (`r4_low_latency`, ported from Quark Engine's `dx10LowLatency`): 0 off, 2 Reflex (the default),
  3 Reflex + boost — driver-paced frames with the full marker flow (simulation start/end, render submit start/end,
  present start/end). **D3D11 renderer only**; the DX12 renderer keeps its own frame pacing.
- **LuaJIT 2.1.0-beta3 GC64** (from [CnRJay/xray-monolith-gc64](https://github.com/CnRJay/xray-monolith-gc64), 64-bit
  LuaJIT) — with the engine's parallel-GC controls (`LUA_GCXR*`), userdata walk hints and the GC cycle counter ported onto
  it, plus the hashed trace penalties (`xr_penalty`) and the `lua_xr_where` / `lua_xr_sample` crash-report and
  sampling-profiler API.
- **Quark Engine 1.5.3 was audited for further ports, and nothing was ported** — deliberately, not silently skipped: its
  "distant sun shadows every other frame" is already covered, stronger, by upstream's sun cascade cache
  (`r4_sun_cascade_cache`), and its "precise culling of invisible distant grass" is already covered by upstream's
  distance + SSA + HOM grass culling.

The full feature list with every console command and its default is in [docs/FEATURES.md](docs/FEATURES.md).

## The upscaler artifact fixes

What you saw with DLSS / FSR / XeSS on, and what fixes it here. All on by default, SSS/Atmos setups included:

- **Volumetric light beams turning into grids (SSS volumetrics, the volumetric sun in Atmos)** — the beams were
  reconstructed by the upscaler together with the scene behind them, and in its history they became grids and bands.
  `r4_upscaler_vol_late` (1) draws the volumetric lights after the upscaler, blended over the reconstructed image at
  output resolution: they stay smooth.
- **Atmos sunshafts shimmering** — the screen-space sunshaft mask is built from jittered, render-resolution depth, so
  its silhouettes changed every frame, and the radial blur spread each change along a whole shaft: shimmer and banding.
  `r4_upscaler_sunshaft_smooth` (1) reprojects the mask to the previous frame with the motion vectors and blends it over
  time, turning the jitter into coverage instead of a new pattern every frame.
- **Smoke and particles becoming grids, laser beams flickering** — particles change on their own but carry the motion of
  the scene behind them, so the upscaler accumulated them into grids; laser beams are thin and bright and follow the
  weapon with no motion vectors of their own, so they flickered. `r4_upscaler_fx_late` (1) holds blended particles and
  laser beams out of the scene and draws them after reconstruction at output resolution.
- **Ghosting and smearing of rigid props** (crates, items, doors that move or rotate) — rigid dynamic meshes built their
  previous world matrix as identity and wrote garbage motion vectors, so the upscaler smeared a moving prop and ghosted a
  rotating one. The port keeps a per-object previous world matrix (one frame of history) for every sorted dynamic draw:
  true object motion for DLSS / FSR / XeSS and SSS's TAA.
- **SSS AO/IL artifacts (out-of-bounds sampling, a collapsed corner)** — `phase_ssfx_ao` / `phase_ssfx_il` render at
  1/1..1/8 of the resolution, but the shaders saw the raw divisor: at 0 (AO off) or above 8 they sampled outside the
  buffer or collapsed to a corner. The clamp passes the shaders the same clamped factor the viewport uses.

## The mod shader compatibility pack (`extras/upscaler_shader_pack`)

The gamedata-side halves of the same work (from brodrigz 1.0.3 / his Atmos RC8.2 + Glossy Puddles v2.7 targeting branch,
on m1RAGE5's original DLSS-FSR3 compatibility patch, adapted to this engine's shader contract: `upscaler_params`,
`upscaler_temporal_jitter`, `ssfx_upscaling`). The engine-side halves are already in the engine; these shaders replace
the matching files of SSS 23.5, Atmos RC8.x, Glossy Puddles and Beef's NVGs so they sample, dither and move correctly
while upscaling.

**Install:** copy the `gamedata` folder from the variant that matches your mods over your `Anomaly\gamedata` (or pack it
as an MO2 mod with high priority over SSS). Which variant:

- `gamedata/` at the pack's root: **Atmospherics RC8.2 + Glossy Puddles v2.7** — the target setup;
- `atmos_rc82/`: Atmos RC8.2's `atmos_hud_mtl.h` and `screenspace_shadows.h` (the temporal dither re-seeded while
  upscaling, so the shafts and shadows do not shimmer into patterns);
- `sss235/`: SSS 23.5's own `deffer_impl_flat.ps` (no Glossy Puddles ripples);
- `glossy_puddles_sss/`, `glossy_puddles_pbr/`: the Glossy Puddles variants;
- `better_beefs/` (+ `better_beefs_atmos_rc82/`): Beef's NVGs, working at output resolution after the upscaler.

Details and credits: [extras/upscaler_shader_pack/README.txt](extras/upscaler_shader_pack/README.txt).

## Building

Windows, Visual Studio 2026 or Visual Studio 2022 with the v143 toolset, Windows SDK 10.0.26 or newer. Open
`src/engine-vs2026.sln` and build the **DX11-AVX** and **DX11** configurations — DX11-AVX produces `AnomalyDX11AVX.exe`
**and** `AnomalyDX12AVX.exe` (the DX12 exe is built in the DX11-AVX configuration), DX11 produces `AnomalyDX11.exe` for
CPUs without AVX. The CI workflow [`.github/workflows/msbuild.yml`](.github/workflows/msbuild.yml) builds it on GitHub
Actions: it fetches the NVIDIA DLSS SDK and compiles the FSR 3.1 shaders before building the eight configurations
(DX8–DX11 and their AVX variants) of the branch — and the same eight of the upstream `all-in-one-vs2022-wpo-mt` branch —
uploading the exes and PDBs as artifacts and packing a release. Local builds fetch what they need: the DLSS and XeSS
SDKs are optional for the build (the engine compiles their support in when their folders exist; the XeSS DLLs are
delay-loaded), the FSR shader blobs are compiled by the scripts in `src/3rd party/FidelityFX-FSR3`.

Step by step: [docs/BUILD.md](docs/BUILD.md).

## Saves: LuaJIT 2.1 GC64 warning

**Saves made on other engine builds will not load.** LuaJIT 2.1 GC64 is incompatible with saves made on 32-bit-pointer
LuaJIT builds (the stock engine, Modded Exes, neXt-Ray): old saves will not load, and this was an accepted trade-off of
this build — the 64-bit LuaJIT is what its faster interpreter, its GC64 allocator and the ported engine controls
(`LUA_GCXR*`, `lua_xr_where` / `lua_xr_sample`, `xr_penalty`) run on. Start a new game.

## Docs

- [docs/BUILD.md](docs/BUILD.md) — step-by-step Windows build
- [docs/FEATURES.md](docs/FEATURES.md) — every feature with its console commands and defaults
- [docs/CHANGELOG-ULTRA.md](docs/CHANGELOG-ULTRA.md) — every commit in this build, grouped by feature
- [extras/upscaler_shader_pack/README.txt](extras/upscaler_shader_pack/README.txt) — the compatibility shader pack

## Credits

- **[GSC Game World](https://www.stalker-game.com/)** — the X-Ray engine and S.T.A.L.K.E.R.
- **[themrdemonized](https://github.com/themrdemonized)** — Modded Exes, the MT-TEST foundation this build stands on
- **[Ozicom23](https://github.com/Ozicom23)** — neXt-Ray: the DX12 renderer, the DLSS/FSR/XeSS upscaling suite, texture
  streaming, the performance overlay, the gamepad support and the rest of the merged work
- **[brodrigz](https://github.com/brodrigz)** — the upscaler-adjacent work this build ports (the late volumetric/particle
  passes, the sunshaft mask blend, the rigid motion-vector fix, the AO/IL clamp) and the compatibility shaders
- **[m1RAGE5](https://github.com/m1RAGE5)** — the original DLSS-FSR3 compatibility patch
- **The [Quark Engine](https://github.com/quark-engine-stalker/quark-engine) team** — `dx10LowLatency`, the source of the
  NVIDIA Reflex port
- **[CnRJay](https://github.com/CnRJay)** — the LuaJIT 2.1 GC64 lineage (xray-monolith-gc64)
- **The SSS (Screen Space Shaders) team and the Atmos (Atmospherics) team** — the shaders this build's upscaler work
  targets and improves on

## License

The X-Ray engine source is GSC Game World's, under its [license](License.txt): non-commercial use only. Third-party code
keeps its own license (`src/3rd party`).
