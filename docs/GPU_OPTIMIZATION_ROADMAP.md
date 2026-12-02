# GPU-side optimization roadmap for the xray-gc64-vram engine

A prioritized list of further optimizations for a GPU-bound system, gathered from the
ecosystem's engines (neXt-Ray's measured commits, the MM Engine's texture residency
model, and the gc64 line's own features). Each item names its source and the measured
gain where one exists. Nothing below is implemented on this branch yet - it is the
recommendation list.

## Where the engine stands after this release

- On-demand texture streaming with small/whole versions (neXt-Ray), MM-style residency
  classes with a VRAM budget and pressure demotion, sky on demand, texture_lod that works
- neXt-Ray's loading optimizations (ini memory parse, XML index, script chunk cache,
  fade transitions, VFS/script preload from the decouple line)
- From the beta.6 base: decoupled render thread (r__mt_decouple), LuaJIT 2.1 GC64,
  Intel masked occlusion culling, GPU grass instancing, meshoptimizer reordering,
  cbuffer dirty-check (r4_cbuffer_skip_unchanged), post ping-pong (r4_post_pingpong),
  far sun cascade cache (r4_sun_cascade_cache), DLSS/FSR DX11 upscaler seam, Reflex

## 1. Shadow maps (the biggest known GPU wins in this ecosystem)

1. **Lamp shadow-map caching with dynamic casters** (neXt-Ray `r4_light_smap_keep_dynamic`):
   a lamp whose dynamic casters are where and as they were drawn keeps its map;
   measured day village 2.10 -> 0.62 ms per frame, frame 17.52 -> 16.16 ms. The most
   impactful single GPU patch neXt-Ray has. `stat_light_keep` counts them.
2. **Far sun cascade cache with trees** (neXt-Ray `r4_sun_cascade_cache_trees`):
   trees and bushes drawn over the cached far cascade instead of freezing; Deck -4.5 ms GPU.
3. **Cascade resolution presets** (neXt-Ray Deck preset): near cascade at 3/4 resolution,
   `r__sun_smap_scale` 1/0.75/0.5 per cascade; measured -0.33 to -0.7 ms on Deck.
4. **Shadow-map atlas packing / scissor rect reuse** (in base partly: null pixel shader
   sun shadow passes, non-sun light scissoring).

## 2. Shaders / material passes

5. **r4_shader_patches SSR sky reflection** (neXt-Ray, on by default there as 0x9FF):
   the SSR gloss pass takes the sky reflection where its result uses it; measured SSR
   1.69 -> 0.71 ms (night village), frame 18.35 -> 17.41 ms.
6. **Shader compile progress + precompiled caches** so first-load stalls don't read as
   GPU cost (neXt-Ray `r4_shader_progress`); keep the shader cache warm across runs.
7. **Selective 16-bit post buffers** only where 8-bit bands (HDR paths), saving bandwidth.

## 3. Draw calls / geometry

8. **Tree + bush instancing** (neXt-Ray: instanced trunks on far cascades), continuing the
   base's 32-byte GPU grass instancing; neXt-Ray reports 4904 -> 2431 draw calls vs GAMMA.
9. **UI 3D icon atlas** (in the base) - keep verifying mods don't defeat it with loose icons.
10. **Per-pass draw-call budgeting**: sort static geometry front-to-back where depth-heavy
    (grass does it already), extend to details and tree visuals.

## 4. Texture / VRAM (GPU-bound specific)

11. **Per-frame swap budget** is now in (`r4_tex_stream_swap_mb`); tune with
    `r4_tex_res_budget_mb` to the card (e.g. 2048-3072 on a 4-6 GB card).
12. **texture_lod as a per-class floor** (MM's floor LOD model): load world textures at
    a floor LOD and promote on demand rather than 128 px small + whole; MM-style stream
    tables from level.geom density (its most advanced feature, not yet ported).
13. **BC7/BC5 re-encode of the mod's worst offenders**: most Anomaly textures are DXT
    already; a one-time re-encode pass for uncompressed 32-bit textures cuts VRAM and
    bandwidth ~4x for those (batch tool, not engine change).
14. **Anisotropic clamp** (x8 instead of x16 on far materials): measurable on Deck
    (-0.18 ms); tiny on desktop but free.

## 5. Upscaling / frame pacing

15. **DLSS/FSR presets per quality mode** are in the base (r4_dlss_preset); add a
    user-facing preset selector in the options if not exposed.
16. **Frame generation** is DX12-only in neXt-Ray (FSR 3 / DLSS FG); on DX11 the
    alternative is keeping `r__mt_decouple` on (render submission overlaps the next
    game frame) - already the default here.
17. **Variable rate shading** (`r4_vrs`, tier 2): neXt-Ray found little gain on Deck;
    worth one measurement on a desktop card (shading rate 2x2 on distant geometry).

## 6. Bandwidth / targets

18. **Render-resolution presets** (0.75/0.85 internal with DLSS) as a launcher choice.
19. **Hi-Z occlusion** is in the base (native_hiz shaders); verify it stays enabled with
    mods' custom shaders, and keep the Intel MOC software occluder on for CPU-side cull
    feeding fewer draws to the GPU.
20. **R11G11B10F vs R16G16F** G-buffer/target audit (post targets already ping-pong);
    measure with `stat_gpu_passes` before/after.

## 7. Console auto-apply (the reported issue)

The r4 streaming cvars are read at specific points: `r4_tex_stream` and
`r4_sky_on_demand` only when textures are created (next level load),
`texture_lod` when textures load, while `r4_tex_res_*`, `r4_tex_stream_swap_mb`,
`r4_tex_res_budget_mb` are read every sweep/second and apply live. So a console
change mid-session "not applying" is that cvar's read point, not a persistence
failure: user.ltx is re-executed at start, and these commands are saved
(`CCC_Integer::Save` writes every command's status). One exception: the
`engine_cfg_ver` migration (v1 -> v2) force-sets `lua_parallel_gc_trigger_mb` once
after an upgrade, deliberately overriding the saved value. Recommended follow-up:
log "applies at next level load" on the load-time cvars, and move `r4_tex_stream`
reads to the sweep (the small/whole state makes that safe for new binds only).

## 8. MM Engine vs neXt-Ray loading comparison (analysis)

- **neXt-Ray** optimizes the *load path itself*: parallel VFS scan, script preload and
  bytecode chunk cache, ini parse from memory, XML indices, shader-bump-name preload,
  fade-to-black transitions removing the loading screen wait ("launch to a loaded save
  ~150 s -> ~76 s", "level transitions up to 2.7x faster, no loading screen").
- **MM Engine** optimizes *what stays resident after the load*: stream tables built
  from level geometry (per-visual texture density), floor/normal LODs with per-frame
  MB swap caps, settle waves after level arrival, bias promotion over time, pressure
  eviction against a VRAM budget, weather-pinned aliases, and CSV measurement of all
  of it.
- This release ports neXt-Ray's load path (plus the decouple line's VFS/script
  preloads) and the MM residency subset that fits our streaming model (classes, budget,
  pressure, swap cap). The unported MM pieces - level-geometry stream tables with
  density-derived target LODs and temporal bias promotion - are items 12 above and
  the largest remaining VRAM win in the ecosystem.

## Sources

- Ozicom23/next-ray-engine commit log (measured numbers cited per item)
- MM Engine 1.1.1 binary strings and gamedata (console variables, CSV stat formats)
- CnRJay/xray-monolith-gc64 beta.5/beta.6 lines and themrdemonized/xray-monolith history
