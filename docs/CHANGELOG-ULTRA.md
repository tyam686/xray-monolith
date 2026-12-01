# Ultra-Ray changelog

Every commit in this build on top of its base, grouped by feature — the subjects exactly as written, from
`git log --oneline 707ca768..HEAD` (379 commits).

- **The base:** Modded Exes MT-TEST 2026.11.27 ([themrdemonized/xray-monolith](https://github.com/themrdemonized/xray-monolith),
  branch `all-in-one-vs2022-wpo-mt`, commit `707ca768`), which replaces neXt-Ray's old fork point (MT-TEST 2026.5.15).
- The first four groups are **this build's own additions**: the merge onto the 2026.11.27 base and its fixes, the
  brodrigz 1.0.3 upscaler-artifact ports with the compatibility shader pack, NVIDIA Reflex, and LuaJIT 2.1.0-beta3 GC64.
- Everything after them is the **neXt-Ray lineage** the merge brought in, ending with its foundation work (the DLSS/FSR
  beginnings, the engine fixes) and its development-branch merges.
- Within a group the commits are in `git log` order (newest first).

### This build: the merge onto Modded Exes MT-TEST 2026.11.27 and its fixes

- `29eaafd38` Merge neXt-Ray (DX12 renderer, DLSS/XeSS/FSR3 upscaling suite, texture streaming, gamepad, perf overlay) onto Modded Exes MT-TEST 2026.11.27
- `c92966732` DX12: a vertex shader output whose register a pixel shader input uses, under another semantic, links to that input as on DX11. 3DSS's reflex reticle shaders write TEXCOORD2-4 into the registers the pixel shader reads as TEXCOORD3-5; the linker matched by name, moved them, and the reticle was invisible (issue #2)
- `d67044cf6` Perf patches: the 3DSS end-of-load fallback ran without the 3DSS patch and read z_3dss_shader_switcher, a script error ~10 s after a load with 3DSS disabled; it runs only with the patch on

### This build: the upscaler artifact fixes (brodrigz 1.0.3 ports) and the compatibility shader pack

- `efdb2b452` Upscaler: the mod shader contract + the brodrigz/m1RAGE5 compatibility shader pack
- `eb09edabf` Upscaler: blend the screen-space sunshaft mask over time (brodrigz 1.0.3 port)
- `8b336bdee` Upscaler: volumetric lights, particles and laser beams after the upscaler (brodrigz 1.0.3 ports)
- `1f68cd217` SSFX AO/IL: clamp the resolution divisor the shaders see (brodrigz 1.0.3 port)
- `35284aad3` Upscaler: fix motion vectors for rigid dynamic meshes (brodrigz 1.0.3 port)

### This build: NVIDIA Reflex (r4_low_latency, from Quark Engine's dx10LowLatency)

- `3d4c76aee` NVIDIA Reflex (r4_low_latency, ported from Quark Engine's dx10LowLatency)

### This build: LuaJIT 2.1.0-beta3 GC64 (from CnRJay/xray-monolith-gc64) and the engine's Lua API on it

- `e815291e6` LuaJIT 2.1: port the hashed trace penalties (xr_penalty) onto 2.1
- `ae7e25e3d` LuaJIT 2.1: port the lua_xr_where/lua_xr_sample crash-report and sampling-profiler API (lua_XRFrame) onto 2.1
- `c731f4aea` LuaJIT 2.1 GC64: build defines for luabind, lua-extensions and xrGame
- `49b24533b` LuaJIT 2.1 GC64: port the parallel-GC controls (LUA_GCXR*, xr defer/inside/worker), userdata walk hints (LJ_GC_UDHINT) and the GC cycle counter onto 2.1
- `0131b6af8` LuaJIT 2.1: re-apply the engine's LUA_GCXR* GC control constants on the new lua.h
- `10a54ee14` LuaJIT: replace 2.0.4 with 2.1.0-beta3 GC64 (from CnRJay/xray-monolith-gc64)

### neXt-Ray: the DirectX 12 renderer (AnomalyDX12AVX.exe)

- `b043e8aad` Renderer shown as DX12 in the DX12 exe: the options' renderer entry (both exes report renderer_r4, labelled DX11) and the performance overlay's resolution line (DX11 / DX12)
- `165edf98f` DX12: frame starts paced by the GPU's progress (r__dx12_gpu_pacing, on): the swap chain's waitable object, released as vkd3d-proton's present thread retires presents, let the frame starts come in pairs with the recording worker in between (12 and 21 ms with the GPU at an even 16.4 ms), so the game's time steps and motion juddered (user: jitter with FSR); now each frame waits for the GPU to finish the frame r4_frame_latency before it. Frame generation's swap chain keeps its own pacing
- `e9c7b60b0` DX12: vertex outputs move onto the registers the pixel shader reads them from (deffer_model_flat.vs writes SV_Position to o6, the 3DSS lens depth pass models_scope_zwrite.ps reads it from v0: its pipeline was refused and the lens depth and mask never written, black sky in the scopes); UAV barriers between dispatches also for resources with per-subresource states; run_string in remote console test sessions (-remote_console)
- `24052b6bd` DX12 exe: the 3DSS lens depth pass (from dlss-deck) through the renderer's D3D type names
- `4821b2f32` DX12: the level load task's loading screen draws (under the engine's loading-title lock) noted as the known other-thread caller, three log lines at most
- `c91e06da4` DX12: texture copies from loader threads through the initial uploads; context calls from other threads logged with their stack
- `6dc88c949` DX12: pipeline cache on disk (appdata/shaders_cache/dx12_pipelines.bin), created again in the background at start
- `6c4af8aaa` DX12: commands recorded on a worker thread (r__dx12_threaded, on by default), as DXVK records Vulkan on its own thread
- `e47f9d140` DX12: SRV tables reused within a frame by content (view ids, null slots by dimension), an equal table is not set again; descriptor tables copied in one call; scissors set again only when ScissorEnable changes; stat_dx12 [seconds] logs the commands per frame (draws, barriers, pipeline, root signature and table sets, root CBVs, submissions) and the barriers by pass
- `45a55432d` DX12: recorded work goes to the GPU during the frame (at a change of render targets after 48 draws, within a pass every 256), not all at Present: the GPU waited for the CPU to record the whole frame, CPU and GPU time added up and under vsync the game ran at 40 fps where the D3D11 exe made 60, the GPU clocking down while it idled
- `500997603` DX12: textures named .dds holding another image format (GAMMA's shaders\lut_atlas.dds is a PNG; D3DX loaded it by content) decoded through WIC, the color grading LUT was a 4x4 placeholder and turned the image into one color; the linkage fix also moves vertex shader outputs the pixel shader doesn't read off the registers it reads (models_selflight.vs SV_Position under accum_emissive.ps TEXCOORD0)
- `6a1f7653c` DX12: trace lines built in std::string (make_string's type)
- `e81e17c43` DX12: vertex shaders linked to pixel shaders reading inputs they don't write get a copy with those outputs declared and set to 0 (models_selflight + accum_emissive, ssfx_water: D3D11 drew them, D3D12 refused the pipeline); r__dx12_trace [frames] logs every draw, dispatch, clear and copy with shaders, targets and the resources each stage reads; render targets carry their names for it
- `5b2e33ab3` DX12: r__dx12_dump_rt [all | names] writes render targets at the end of a frame to PNGs in the screenshots folder, with each channel's min/max/mean in the log (debugging the level image)
- `768934805` DX12: small dynamic buffers keep their data across frames; pipeline failures explained in the log; screenshots at the end of the frame
- `fd8659241` DX12: noise mips built from an assigned xr_vector (no range constructor)
- `ce4b87c47` DX12 exe (AnomalyDX12AVX.exe): the R4 renderer on native D3D12, built next to the DX11 exe in the DX11-AVX configuration

### neXt-Ray: upscaling (DLSS, FSR 3.1, XeSS), frame generation and overlays after the upscaler

- `3f373f7fe` Night vision after an upscaler sized as without one: its passes run with the render size set to the output's (screen_res, the blur buffers' kernels), the position buffer they read by pixel stretched to that size (r4_upscaler_nvg_res). At render resolution the grain and the blur came out larger by the upscale ratio: blocky and blurred on the Deck with FSR performance (640x400 -> 1280x800)
- `2241a1eb8` Night vision, gas mask, heat vision and shader scopes after an upscaler: their result reaches the upscaled image again (post_result copied into rt_Generic_0->pSurface, the render resolution target, while phase_screen_overlays_upscaled points rt_Generic_0's texture at the upscaled image; it copies through the textures again, as before r4_post_pingpong). Beef's NVGs under FSR showed a red disc instead of the green image, DX11 and DX12; GAMMA's own engine shows it green
- `38b20fe27` Upscalers: with OptiScaler installed (OptiScaler.ini next to the exe) an upscaler no longer used keeps its library loaded until the game exits, only its feature released (ReleaseUpscaler): the options menu's startup probe shut NGX down again, OptiScaler's DLSS crashed there (Fedora, an RTX GPU, FSR selected: the crash on every start); the same for switching the upscaler and the renderer's destroy
- `53e46a65b` Intel XeSS upscaling and frame generation (DX12), frame generation as one menu choice, D3D12 render targets zeroed, 2D text while upscaling, remote UI testing
- `61bacbb03` GAMMA release: no 3DSS lens fix zip anymore, the engine patches the stock 3DSS lens shaders in memory (r4_upscaler_lens_patch), so the addon is removed with its notes and credits line
- `6cb8cf07c` Upscaler: the PDA screen after the upscaler at output resolution (r4_upscaler_pda_late, 1, live). SSS's pda_overlay sampled its full resolution $user$ui but was drawn in the scene at render resolution and, writing no motion of its own, smeared by the upscaler: the PDA was unreadable with DLSS/FSR (PC test). It's held back from the scene's HUD and drawn over the upscaled image, depth tested against the scene's depth scaled up (the late 3DSS lenses' pass). Without an upscaled image as before onto rt_Color. Drawn late it skips the passes after the forward HUD (LUT, bloom, DOF), as the late lenses do
- `7381267a6` Upscaler: SSS grass jittered over the whole blade (r4_upscaler_grass_jitter, 1). deffer_grass.vs takes the TAA jitter only below a height of 0.1, so the blades were never jittered and the upscalers, which take the jitter back out of every pixel, kept them at render resolution: pixelated grass with DLSS (less with FSR), worse at lower internal resolutions, while the rest was sharp (PC test). The condition also passes while the upscaler's jitter is on (nextray_upscale_jitter), patched in memory when compiled under its own cache name; without the upscaler SSS TAA is as before
- `1e09e61ff` Upscaler: the HUD UI (detector screens) depth tests against the scene again. It draws after the upscaler over the output image, against HW.pBaseZB at output resolution, which nothing cleared or filled while the scene went to the render resolution depth: the Svarog/Veles screens showed no artefacts or anomalies with DLSS or FSR (PC test). Before the frame's first HUD UI, HW.pBaseZB gets the scene's depth with the HUD models scaled up, the late 3DSS lenses' pass
- `7e4cb2c57` Upscaler mask setting renamed r4_upscaler_reactive: earlier versions saved r4_upscaler_mask (1, 0.5, 0, 0) to user.ltx, which kept overriding the new default (1, 0, 0, 0) after an upgrade and left grass and trees pixelated (most with DLSS, PC test). The old name is no longer read
- `4091250ee` 3DSS lenses after the upscaler with the stock 3DSS shaders (r4_upscaler_lens_patch, 1): when models_scope_reticle(_precise).ps or transparent_hud.ps is compiled without nextray_lens_res, its screen position (I.hpos.xy * screen_res.zw) takes nextray_lens_res instead, in memory (files untouched, 0 without the late lenses = as before). The same one line the lens fix addon changed, for any 3DSS version that has it (4.17 and 5.02 do; the addon's 5.02 copies broke 4.17). Patched shaders compile under their own cache name. Without it, DLSS scope views went soft standing still (no jitter while aiming through lenses drawn before the upscaler)
- `57286c079` Frame generation visible: stat_frame_pacing reports the swap chain's presents (rendered and generated frames on the screen), the performance overlay shows the on-screen FPS with frame generation; options menu: AMD FSR Frame Generation (DX12 exe only) and DLSS Preset (where DLSS runs)
- `020d2f291` FSR frame generation build fixes: shader headers into generated_dx12 (the script's folder is empty in a param default), NOMINMAX for AMD's sources
- `2d4087e1c` DX12: FSR 3.1 frame generation (r4_framegen, vid_restart, needs an upscaler on)
- `2f616f6cc` Upscalers: FSR 3.1.5 (RCAS fix for negative output from FSR SDK v2.3.0), DLSS SDK v310.9.16 and r4_dlss_preset
- `9181324f4` GAMMA release: optional 3DSS lens fix zip (GAMMA-Upscaling-<v>-3DSS-lens-fix.zip, an MO2 mod placed below "3DSS for GAMMA"): its three lens shaders (models_scope_reticle(_precise).ps, transparent_hud.ps) with one line changed each, the lens's screen position from nextray_lens_res, so r4_upscaler_scope_late draws them after the upscaler, magnifying the upscaled image. Without it the engine keeps the stock lenses before the upscaler. Credits to Redotix99, Andtheherois and party50 in the shaders and the notes
- `dab45314d` 3DSS scopes with an upscaler: r4_upscaler_scope_late (1) draws the lenses after it at output resolution, magnifying the upscaled image instead of the render resolution scene (pixelated); their s_prev_frame points at a copy of the upscaled image for the pass, scene depth comes upscaled (nearest render pixel) so the weapon still hides them. Needs lens shaders that take their screen position from nextray_lens_res (the neXt-Ray patch mod's); with the stock 3DSS shaders the lenses stay before the upscaler and r4_upscaler_jitter 2 (default) turns the jitter off while aiming through them: they magnify the frame, so the jitter jumped through them
- `6685498e5` Upscaler history reset over the precache frames after a load or vid_restart (they turn the camera around in place); upscaler mask: foliage weight 0 by default (0.5 let the jittered current frame through on far tree edges, they flickered)
- `591116038` FSR: integer UAV clears take the float's bits (the reconstructed previous depth is cleared to 1.0f = far and written with InterlockedMin of asuint(depth); converted to the integer 1 nothing was ever written, every pixel counted as disoccluded every frame and FSR kept no history: edges, poles and cables shook with the jitter)
- `61132389e` 3DSS lenses after the upscaler only when their shaders support it (every lens shader reading screen_res also takes nextray_lens_res, i.e. the patch mod's): with the stock 3DSS shaders they stay before it. r4_upscaler_jitter 2 then turns the jitter off while aiming only when the frame before drew lenses before the upscaler (iron sights and late lenses keep it)
- `45b05ccfc` r4_upscaler_scope_late (1): with an upscaler the 3DSS lenses draw after it, at output resolution, magnifying the upscaled image (they magnified the render resolution scene before the upscaler: pixelated). Their s_prev_frame points at a copy of the upscaled image for the pass, scene depth comes upscaled to output resolution (nearest render pixel) so the weapon still hides them; screen_res stays at render resolution, the lens shaders take their screen position from nextray_lens_res (patch mod: models_scope_reticle(_precise).ps, transparent_hud.ps). The jitter stays on while aiming then (r4_upscaler_jitter 2 only turns it off without the late lenses). Patch mod: the lens jitter correction removed
- `35b32ea2e` r4_upscaler_jitter 2 (default): no jitter while aiming down sights (aim-in factor past 0.05). GAMMA's zooming 3DSS scopes magnify the frame without the second viewport (stat_upscale_frames: svp inactive), so the jitter jumped through the lens by the magnification; jitter off while aiming fixed it (user check). Lens jitter correction (shader patch bit 0x200) off by default: no visible effect
- `c12f43202` r4_upscaler_jitter: 1 on, 0 off, 2 off while a 3D scope's second viewport is active (to find the zooming scopes' jumping image); stat_upscale_frames <n>: the next frames' second viewport and upscaler state (delay, upscaled, jitter, previous jitter) to the log
- `0b5ddb4fa` 3DSS scope with an upscaler: the lens reads the frame before's scene (rt_Generic_temp is copied after the combine, the lens draws with the weapon before it), so it samples S(p - j) + j_prev; nextray_upscale_jitter_prev carries the frame before's jitter (0 when it wasn't upscaled). With this frame's jitter the image still jumped by the magnified difference
- `66e4e414a` 3DSS scope with an upscaler: the lens magnifies this frame's scene, which carries the jitter, so it samples S(p - j) + j (the magnified jitter, j * zoom, was left after FSR removed j: the image jumped with the jitter pattern); upscaler mask: foliage weight 0 by default (0.5 let the jittered current frame through on far tree edges)
- `20125e43e` FSR: integer UAV clears take the float's bits (the reconstructed previous depth is cleared to 1.0f = far and written with InterlockedMin of asuint(depth); converted to the integer 1 nothing was ever written, every pixel counted as disoccluded every frame and FSR kept no history: edges, poles and the 3D scope shook with the jitter)
- `0b8bed4c0` Upscaler jitter for the 3DSS scope: nextray_upscale_jitter (the upscaler's jitter only, zero without one); patch mod: scope lens, reticle and transparent HUD jittered like the rest of the frame and the scope image sampled at the jittered position (bit 0x200, on by default): FSR shifted the unjittered scope back and forth every frame
- `f230d7dc9` Upscaler history reset over the precache frames after a load or vid_restart (they turn the camera around in place; under dbg_freeze the history stayed in the image); patch mod: IL's SampleLevel change dropped (measured 0.05 ms slower)
- `d78333087` FSR: 16-bit math shader permutation (r4_fsr_fp16, default on); water SSR passes skipped when no water is in view
- `4ffcf31bc` Upscalers: gas mask, night vision and shader scopes after the upscaler at output resolution; a mask of scope lenses (stencil 254), foliage and HUD where DLSS/FSR trust the current frame (r4_upscaler_mask, r4_upscaler_late_overlays)
- `a4c7ec527` Upscalers: gas mask, night vision and shader scopes after the upscaler at output resolution; a mask of scope lenses (stencil 254), foliage and HUD where DLSS/FSR trust the current frame (r4_upscaler_mask, r4_upscaler_late_overlays)
- `8d8402104` Options: offer only the upscalers the GPU supports (r4_upscaler_available)
- `ae73b1d87` FSR: default r4_fsr_tuning 1,1,1,1
- `8d3794ef8` FSR: r4_fsr_tuning and r4_fsr_debug_view console variables
- `b61e56f9d` R4: texture LOD bias while upscaling
- `2219683c2` R4: FSR 3.1 upscaler on D3D11, generic upscaler selection
- `38ee423b5` FSR: zero-init accumulate locals for fxc, document local patches
- `24f65ef44` FSR: compile shaders from relative paths through wrapper files
- `d65180e79` FSR: fix fxc argument splat
- `ef695cdb5` FSR: vendor FidelityFX SDK v1.1.4 FSR 3.1 upscaler sources, cs_5_0 shader compile check
- `5761c5d45` Options: DLSS on/off and mode in Video > Advanced
- `052c277a7` R4: DLSS - allow switching r4_dlss with vid_restart
- `c9a5f463a` R4: DLSS - size 3D fluid ray targets to the scene resolution
- `5d647f83f` R4: DLSS - reset backend state through public OnFrameEnd
- `b421817e9` R4: DLSS Super Resolution (MVP)

### neXt-Ray: HDR

- `90baf27a9` HDR scene highlights without flicker at edges: the scene map is jittered (TAA, upscaler), so what is raised follows the final pixel: its brightness the map's (now filtered) but no more than the pixel's own SDR brightness gives, the sky mask averaged over 4x4 texels on pixels bright enough to be sky (dark objects next to the sky or a lamp were raised or not as the jitter moved the edge); a reload's end that fires because fire is held logs the key holding it (a weapon firing on its own after a reload)
- `beb9895c5` HDR scene highlights: knee 0.2 and sky 3 by default (user's pick on the Deck OLED, village in clear sun, paper white 320)
- `7bf7680d2` HDR scene highlights: above the knee the curve blends into s/(1+s/peak's ratio), reaching the peak where SDR reaches white (it rose with SDR's own slope, only lamps and fire raised, little); the sky at r4_hdr_sky (2) times its SDR brightness (GAMMA's sky textures hold nothing above white): combine_2 writes a sky mask next to the brightness (R16G16F), blended between the texels at Present, a dark sky left as it is; split 2 shows the sky in blue
- `25a4c988e` HDR scene highlights: the post-process buffers stay 8-bit (as 16-bit floats GAMMA's image came out near black, Deck Rostok noon: final image mean 0.26 -> 0.008, with or without the combine_2 patch)
- `62d1edc0b` HDR output, scene highlights (r4_hdr_scene, on with HDR output; DX12, vid_restart): GAMMA's combine_2 (the Screen Space Shaders 23 patch) also writes the scene's brightness as blend_soft sums it (the image's inverse tonemap and the bloom, before tonemapping again) to an R16F target; Present raises the scene's pixels above r4_hdr_knee (SDR brightness, 0.5) toward the peak by an HDR curve that is GAMMA's s/(1+s) below the knee and rises with the same slope above it, the graded colour scaled by the curves' ratio (r4_hdr_highlights 0..1). The UI stays at paper white: the frame is copied before the UI and pixels that differ at Present are left as they are; the least of the four scene texels around a pixel (no raise spilling onto dark pixels at bright edges), none on pixels graded dark. The post-process buffers are 16-bit floats in this mode (the brightness near white without 8-bit steps). SDR and HDR output without it unchanged
- `02cfebdfc` HDR: r4_hdr_expand raises what is brighter than mid-grey (was: above half white, squared), SDR white at the peak at 1; r4_hdr_debug_split 1/2/3 compares the right half (the raise / where it applies / all at the peak's ratio); tree shadows kept in the far cascades by default (r4_sun_cascade_cache_trees 2)
- `4d34400e5` HDR output (DX12, r4_hdr_output, Video > Basic HDR and HDR Brightness): the frame drawn in SDR as before and converted to HDR10 at Present, so GAMMA's look stays (Steam Deck OLED: HDR on in Display, DXVK_HDR=1); far sun cascades keep their trees too (r4_sun_cascade_cache_trees 0/1/2, Deck -4.5 ms GPU, tree shadows there stop swaying); FSR frame generation's interpolation on the compute queue (r4_framegen_async, Deck +5% fps, half the queued time); variable rate shading (r4_vrs, tier 2, off: little gain on the Deck); tree shadow trunks instanced (main declared under #ifdef in SSS's shader); GPU markers inside the kept sun cascades

### neXt-Ray: sun and lamp shadow performance

- `e52f43e74` Far sun cascade cache: trees and bushes drawn every frame over the kept map (filtered out of the kept statics, i_static_filter), so their shadows sway and follow the wind on far cascades instead of freezing (seen on a far roof); buildings and terrain stay cached
- `ec26e9038` r4_light_smap_keep_dynamic on by default: day village (frozen, alternating) lamp shadow maps 2.10/2.17/2.11 -> 0.66/0.61/0.62 ms, frame 17.52/18.39/17.53 -> 16.16/16.08/16.15 ms; night 1.19 -> 1.09 ms. Live day: 18.9 lamps per frame have dynamic casters, 12.4 of them unchanged (kept), 6.6 drawn again. Image (frozen, no vid_restart): on vs off 0.18% of pixels differ by 1.06 levels, off vs off 0.24% by 1.04. Skeleton bone hashes once per frame
- `d1e907a8f` Kept lamp shadow maps with dynamic casters (r4_light_smap_keep_dynamic, off until measured): a lamp whose dynamic casters are where and as they were drawn (each draw's visual, shader, world matrix and detail level, each skeleton's bone transforms) keeps its map, drawn with them; stat_light_keep counts them
- `be62a31f6` Kept lamp shadow maps for lamps with trees beyond a distance (r4_light_smap_keep_trees, 20 m), drawn again at an interval (r4_light_smap_keep_trees_refresh, 1 s, one lamp per frame)
- `592138cf1` Sun cascade cache: the far plane parameter renamed (far is a Windows macro expanding to nothing: the kept depth ratio came out negative and every frame refreshed)
- `2396b88c8` Sun cascade cache: more in the kept-box log line
- `c2f448245` Sun cascade cache: the receivers' slab from the camera's depth in the cascade and the range's length (its origin follows the sun light's position); the sun-turn test with the cross product (the cosine rounded to 1)
- `2f5a1a929` Sun cascade cache: the kept-box test on the receivers' slab around the camera, not the cascade's whole depth range (its near corners, 1.2 km toward the sun, swung out at the slightest turn); the window offset at the camera's depth; the drift threshold bounds a far caster's shadow shift
- `061e08e88` Sun cascade cache: log the corner that leaves the kept box while measuring
- `b0ae1a32b` Sun cascade cache: a rounding margin in the kept-box test (the near corners sit on its edge right after a refresh, so every frame refreshed)
- `630b97c88` Far sun cascades kept between frames (r4_sun_cascade_cache): the statics of a far cascade drawn into a map of its own with a grown box, its window copied into the atlas each frame with the dynamic casters and grass drawn over it; refreshed when the sun turns or the view leaves the box; stat_sun_cache
- `b58914f2f` Revert the sun shadow map view mask: 0.1 ms on the near cascade, nothing on the others (each cascade's box is fitted to the view frustum, so the view's footprint already covers almost the whole map)
- `58a735ea9` Sun shadow maps masked to the view's footprint (r4_sun_smap_mask): the map cleared to the near depth, the view frustum's hull on it drawn at the far depth, so casters outside it fail the depth test before shading
- `549012924` Shadow map draw order (r4_smap_order): trees and bushes after the opaque casters, front to back from the light, so hidden leaves fail the depth test before shading
- `87856cbc8` Kept lamp shadow maps: public texture apply (build fix)
- `661fe2d41` Kept lamp shadow maps: the lamp's view pointer reset for every lamp of the batch (a volumetric-only lamp kept a stale one)
- `42d4d93fe` Lamp shadow maps kept between frames (r4_light_smap_keep): a lamp that doesn't move, with no trees, dynamic objects or grass in its volume, keeps its shadow map in a texture of its own and samples it in place of the atlas; stat_light_keep
- `3140a399f` Lamps: spatial queries of their dynamic objects in parallel ahead of the shadow loop (r4_lights_parallel_query)
- `984d8e60b` Revert the light shadow cache: copying the cached maps into the atlas cost more GPU time than drawing them (2.9 -> 5.6 ms at lamps), no CPU gain
- `e3407afb1` Light shadow cache: the copy binds the atlas itself (the engine binds targets lazily, the copy often wrote nothing: lights shone through the ground and flickered)
- `f3b04563a` Light shadow cache per light instead of per atlas batch
- `f05184319` Light shadow cache: trees and bushes drawn each frame instead of keeping the batch uncached; miss reasons
- `5d705b4dc` Light shadow cache: atlas positions to int explicitly (brace init narrowing)
- `855919e01` Light shadow cache (r4_light_shadow_cache, stat_light_cache)
- `0e409ebd0` r4_sun_caster_cull on by default
- `fc885e37f` Sun shadow caster culling against visible receivers (r4_sun_caster_cull, off; stat_sun_casters)
- `4cc71d605` Sun cascades: cull the static geometry of all three at once (r4_sun_parallel_cull)
- `d515f8951` Sun shadows: per cascade shadow map resolution (r4_sun_smap_scale)
- `f231fdc90` Revert "Sun shadows: thin out small trees in the far cascades (r4_sun_tree_shadow_cull)"
- `5bded0b54` Sun shadows: thin out small trees in the far cascades (r4_sun_tree_shadow_cull)
- `b1b817d97` Revert "Sun shadows: redraw the far cascades every second frame (r4_sun_cascade_cache)"
- `c060bafd7` Revert "r4_sun_cascade_cache: off by default, far sun shadows flicker with it on the Steam Deck"
- `72dbc5ed5` r4_sun_cascade_cache: off by default, far sun shadows flicker with it on the Steam Deck
- `ff1e9f9e0` Sun shadows: redraw the far cascades every second frame (r4_sun_cascade_cache)

### neXt-Ray: occlusion culling, instancing, constant buffers, parallel bones and post-process

- `6fadfd31b` Parallel bones: a model is drawn once its held update callback has run (foot IK, which also lowers the whole body to the ground, ran after all models' bones; a model drawn in between lacked it and dipped for a frame, NPCs bouncing on slopes). The wait takes no lock: the callback ray-picks other models and takes theirs
- `6a6a13a78` Revert "Parallel bones (mt_calc_bones_parallel): the models' update callbacks run after the parallel pass, one model after another; the IK feet ray-pick the models around, taking their locks, and two stalkers close by deadlocked the game (each worker held its model's UCalc_Mutex and waited for the other's in CCF_Skeleton::BuildState, the main thread then waited in CSkeletonX::_Render)"
- `5403ba62b` Parallel bones (mt_calc_bones_parallel): the models' update callbacks run after the parallel pass, one model after another; the IK feet ray-pick the models around, taking their locks, and two stalkers close by deadlocked the game (each worker held its model's UCalc_Mutex and waited for the other's in CCF_Skeleton::BuildState, the main thread then waited in CSkeletonX::_Render)
- `de3768198` Parallel bones: the update callbacks held back and run one model after another once all bones are done (foot IK ray-picks other models and takes their locks; two models picking each other on two threads deadlocked the game, seen in the village)
- `be3f4123c` Bones of the models in view in parallel (mt_calc_bones_parallel): animation tracks first, one model after another as before (their end callbacks can run Lua), then each model's bones on all cores under its own lock
- `dc8e9a381` Post-process ping-pong (r4_post_pingpong): fog scattering, motion blur, depth of field, LUT, gas mask, night vision, heat vision, shader scopes and SMAA exchange rt_Color and rt_Generic_0 instead of copying the image back after each pass; one copy at the end of the chain leaves both targets as before
- `c9b7c82e6` Shader table switch: per-frame handlers skipped when every constant buffer of the table was written in this render already (buffers are shared by all shaders of one layout)
- `bccb38cc1` Shader table switch: the constants with handlers listed per table; a table bound again in the same render runs only its registering handlers (per-frame values hold), not all of them
- `7b7a34317` Per-frame constant handlers: the epoch member outside the DX10 block (R1 build)
- `47b2c8f66` Per-frame constant handlers run once per render (r4_constants_per_frame): environment, camera and console values are written at the first shader change of a render only, not at every one (set_Constants: tables, ~1.5 ms per frame at test1)
- `7b4909866` Parallel main view culling off by default (no fps gain on the Deck: GPU-bound, 4 cores)
- `a0996dfd1` Parallel main view culling: brace-initialize the worker random generator (it parsed as a function declaration)
- `6a066a464` Parallel main view culling: children cast to dxRender_Visual*, worker random generator at file scope (build fix)
- `28bdfc527` Main view static geometry: visibility tests in parallel (r4_main_parallel_cull); set_Constants scopes
- `29e6cb33b` Constant buffers: set_Constants assigns and binds only the slots that change, flush_cache only the bound buffers
- `71f71ece7` Hi-Z: read the depth copies in order (separate read and write counters)
- `df982e5f7` Occlusion culling also for the main view's dynamic objects
- `2166228d7` Occlusion culling of the main view's static objects against recent scene depth (r4_hiz_cull)
- `ae2006f9d` Revert "Tree instancing in the sun shadow maps (r4_tree_instancing)"
- `cbbb28884` Revert "Tree instancing: choose the variant before the state compare, also for runs of one"
- `b81ec9fba` Tree instancing: choose the variant before the state compare, also for runs of one
- `f19cef1f2` Tree instancing in the sun shadow maps (r4_tree_instancing)
- `7b7652382` Constant buffers: upload only when a draw changes what they hold (r4_cbuffer_skip_unchanged)

### neXt-Ray: frame pacing

- `9e8668abd` Frame time smoothing (r__frame_time_smoothing, on in the DX12 exe): the game's time step is the mean of the last two frame intervals, so motion follows the evenly paced screen when the frame starts come in pairs (12/21 ms with the recording worker); GPU pacing off by default again (even frame starts but ~8 ms more input latency on the Deck: 35 vs 27 ms); frame pacing CSV with the game's time step (step_ms)
- `708b6b502` Just-in-time frame start: the sleep follows the GPU's idle time (halved when the GPU waited, grown by the queue time above a learned floor, DXVK's own submission time), present blit from a longer window; off by default until measured on more scenes
- `342924588` Just-in-time frame start (r4_frame_jit, r4_frame_jit_margin): the frame sleeps at its start so its first GPU work reaches the GPU as the previous frame finishes; a feedback loop on each frame's queue time and the GPU's idle time sets the sleep, a completion fence ties the GPU clock to the CPU clock. stat_frame_pacing adds sleep, GPU idle, queue time and latency (frame start to GPU done)
- `ed0ecfcf3` Frame pacing: the latency wait owed from the swap chain's creation and after every Present, taken at the frame start or before a Present outside the frame loop; no slot taken at creation (that made r4_frame_latency one frame stricter than asked)
- `886ac7d3f` Frame pacing: the first frame's latency slot taken at creation (the CPU ran one frame further ahead than asked), a waitable swap chain created anew at vid_restart so r4_frame_latency applies, and the GPU-side frame interval (consecutive GPU completions) in stat_frame_pacing
- `0f9c5a648` Frame pacing: one latency wait per Present also for frames drawn outside the frame loop (the loading screen), so the waitable object's count stays balanced
- `09abe7963` Frame pacing: the swap chain's frame latency waitable object (r4_swap_wait, r4_frame_latency), waited at the frame start before input and game logic instead of blocking in Present; stat_frame_pacing logs each frame's interval, wait, CPU, Present and GPU time to a CSV with a summary

### neXt-Ray: shader warm-up, compilation progress and the shader cache

- `4e93c37b5` Shader compilation windows (the start's progress and "Compiling shaders: N" during the game) shown with the statistics overlay only (perf_overlay)
- `0108b3cb6` Shader compiles during the game shown (r4_shader_progress): "Compiling shaders: N" at the bottom of the screen while shaders are compiled from source (no cached variant) or D3D12 pipelines are created when first drawn, and for 2 s after the last one, counted per burst. Hidden while the start's progress window shows
- `9768cdbd3` Shader compilation progress at the game start (r4_shader_progress, 1): a window at the bottom of the screen with the count and a progress bar while the shader warm-up (DX11) or the pipeline cache (DX12) creates the shaders of earlier runs in the background, then done with the time for 4 s. Display-only, the menu and the game run on meanwhile
- `fc5e6d2a1` r4_shader_patches: bits of the neXt-Ray patch mod's shader changes in use, passed to the shaders as NEXTRAY_PATCHES and in the variant name (each change kept next to the original code, vid_restart switches); patch mod: shader changes from the audit (far sun fade over the used part of the map, SSS extra lights' empty slots, tree benders in reach, SampleLevel in AO/IL/fog/debanding, fog and SSR blur early-outs, sky-only debanding, terrain layers of weight 0 not fetched)
- `98aa6f501` nextray_benders.z = 1 marks the bender counts valid; NEXTRAY_SDR define (8 bit scene buffers) in the shader options and the variant name
- `cb405800e` Render fixes and savings from the shader audit: far sun cascade's unused map area cleared on the cache path (r4_sun_smap_scale left an earlier cascade's depth there) and its scale passed to shaders (nextray_smap_scale); shader cache keyed by a fingerprint of the shader sources (changed shader mods compile anew); SSS extra lights: passes with four empty slots skipped, empty slots marked faded; SSS blur straight into its target (one copy less); light sort comparator made a strict ordering; parallax refine defines only when on (the shaders test #ifdef); tree benders out of reach moved last per tree (nextray_benders); dbg_freeze for screenshot comparisons
- `78caf24fa` Shader warm-up at the game start (r4_shader_warmup): a background thread creates every cached shader of the current settings at the first frame, so DXVK compiles them before a level first draws with them; level loads unchanged

### neXt-Ray: texture streaming and memory

- `7a667bd2b` GPU memory accounting: no D3D calls under its lock. track() asked the resource for its ticket and attached it under s_lock while the main thread, freeing a resource, held D3D's own lock in Ticket::Release and waited for s_lock: texture loading threads and the main thread deadlocked at a save's load (D3DMetal on macOS, every load). The ticket is counted first and attached after; one that isn't attached or is replaced by another thread's is uncounted by its last Release
- `f000248f3` Texture streaming on by default (r4_tex_stream 1)
- `cee9163da` r4.cpp: tex_streaming declared before CRender::destroy (build fix)
- `cb9a1e8c8` Texture streaming, stage 1 (r4_tex_stream, off by default): world textures small until used
- `76718dc01` Sky on demand: never wait for a weather texture, draw the previous one until it is loaded
- `39a99a682` Weather sky textures on demand (r4_sky_on_demand)
- `3c731d590` texture_lod: keep scope reticles at full detail, never ask D3DX for a skip
- `e3d5426a8` texture_lod: skip DDS mip levels ourselves, D3DX11 ignores the request
- `7f452a047` GPU memory accounting: textures, render targets and geometry by kind

### neXt-Ray: Lua, LuaJIT, luabind and A-Life

- `df8f0b8ec` LuaJIT: trace abort penalties in a 4096-slot table hashed by the bytecode's address instead of 64 round-robin slots (J->penalty left in place, the VM's offsets unchanged). With GAMMA's thousands of hot spots a slot was reused before its bytecode reached PENALTY_MAX, so nothing was blacklisted and traces through the engine's C functions aborted all game long (recording ~6-7% of NPC update time, the aborts' SEH unwinding ~8%). Deck village flight: deferred NPC updates 4.0-4.3 -> 3.6-3.7 ms, the actor's scripts 2.04 -> 1.86 ms, 57.4-57.8 -> 58.4-58.9 fps (as with jit.off)
- `b508533b6` luabind: find_class answered from a cache by the type_info's address (the class map compares type_infos by their decorated names, strcmp on MSVC; every C++ object pushed to scripts and every overload match looks its class up); HUD custom statics and an inventory box's object(name) looked up with the name made a shared string once (compared with a const char*, each static or item made one: a string container lookup under its lock). Deck village flight, Lua sampler: scheduled objects' updates -10.7%, the actor's update -4.5%; stat_cpu_passes lists 50 rows of other threads
- `b23426675` XML: a node's children of one tag indexed at the first look-up past the 16th, so NavigateToNode finds the n-th at once (the same walk, same nodes; documents don't change once parsed, DXML edits the text before). The first random-profile NPC spawn of a session loads every specific character, each walking GAMMA's character file from the start to its own: Deck 721 -> 230 ms (the ~0.8 s smart terrain respawn stutter)
- `6624601bc` luabind: too few arguments gives a lua error instead of reading past the overload table
- `e6dbefaba` CSE_ALifeOnlineOfflineGroup force actualize before calls;
- `fa4e7901f` remove empty checks, .begin has actualize call nullptr check in synchronize_location
- `8c808d040` Guards Spawner's on_enemy_eval (every enemy check of every NPC) does its lookups only for the guard that is one of the two characters, same result (known version only; ~10% of the NPCs' update time once guards are out); server objects by id from an array instead of a search of the A-Life object map (alife():object, alife_object); get_object_squad given a game object goes to its server object at once (its group_id look-up only missed). Deck village flight, first flight: NPC update time -5%, CPU 13.4 -> 12.6 ms per frame, 56.1 -> 57.6 fps
- `698803e88` Squads coming online spread over frames: spawn_antifreeze's prefetched objects stop spawning after spawn_frame_budget_ms (4) in a frame, each with its items in the same frame (Deck: the level's longest frame step 330 -> 36 ms); alife_scheduled_budget_ms on by default (5); a spawned character's specific character picked from data looked up once instead of a shared data lookup per character description at every spawn (a quarter of a squad's spawn with GAMMA); stat_lua_sample samples C++ stacks too (the stack copied while the thread is held and unwound after, names from the .sym); spawns over 10 ms to the log while stat_frame_pacing records
- `d23127148` Game objects keep one script object while they exist (luabind: classes set xr_set_cached() pushed from a registry cache, forgotten in the object's destructor; Deck village flight 5.8 -> 3.3-3.5 million engine objects made by scripts); GAMMA's simulation_objects.get_server_entity through an index instead of a scan of ~1000 objects (known version only, ~2 s of a 3-minute flight on the Deck's main thread); rain drops born at most a 16th of them a frame (a weather set at once: 20-25 ms of rays in one frame -> ~2 ms); slow frame callbacks, realtime scheduled objects and registration to the log while stat_frame_pacing records; stat_lua_sample samples the actor's update too
- `b959a7678` Fewer stutters (Deck village flight: 1% low 28 -> 32.5 fps, longest frame 83-140 -> 40-45 ms, none over 50 ms): A-Life's scheduled objects stop starting after alife_scheduled_budget_ms and the rest are done in the next frames (off by default, 5 in the Steam Deck preset with lua_parallel_gc_paced 2); device(), alife(), game_graph(), get_console() and get_hud() return the same script object instead of a new one per call (3.2 of 9 million luabind objects per flight); 3DSS no longer makes HUD models of the weapons NPCs carry (7-45 ms each); stat_lua_sample <s> (A-Life's and NPCs' update time by Lua function), stat_luabind_objects, [Scheduler] and [HUD] spikes in the log while stat_frame_pacing records; gamepad: button glyphs in prompts (Xbox or PlayStation by the pad, gp_glyphs), Options > Gamepad > Buttons Overview, LT+R3 the alternative aim (added to saved layouts where free)
- `fc86661c3` Lua GC paced on its worker thread (lua_parallel_gc_paced, 1 by default: no GC work in scripts on the main thread, finalizers on the main thread at the start of the level's frame; 2: finalizable userdata separated in steps after the atomic phase, Deck village flight 49 -> 56 fps, 1% low 17 -> 28 fps, being tested); hang watchdog (hang_watchdog 60 s: a frozen game writes a crash report naming where Lua is stuck and every thread's stack, then closes); GAMMA mod patches moved into the engine's gamedata, each applied only to the mod's known version (bytecode fingerprints), the patch mod keeps only shaders; README cut to highlights, docs/FEATURES.md and docs/DEVELOPMENT.md; splash from tools/splash (new background, DX11/DX12, optional version)
- `c69efeaae` XML id tables: std::unordered_set for the ids (robin_hood's node set doesn't build with a pointer key)
- `b41eba11e` XML id tables (characters, dialogs, info portions...) at the game start: the duplicate id check through a set of the ids' shared strings (it compared every new id with all before it, making two shared strings per compare) and the items walked from one to the next
- `e99c066b2` neXt-Ray performance patches: zzzz_nextray_load.script, level load costs of mods; story_objects.get_story_se_item finds a story item through alife_first_id_of_section_native when its source is the known one (two level change mods' first updates, ~0.2 s: 65534 luabind lookups per story id)
- `ef1d5b30e` DXML: getElement splits an element's text once per text (queries split every element again for every query; each call still returns new tables filled the same way), slaxml's parse_includes and dxml_core's openXMLFile join their strings once instead of appending to them per line and per byte. Scripts at a level change 3.23 -> 2.66 s (Deck, 4 transitions each; PAW's map spots 0.98 -> 0.30 s), appdata\dxml_check compares the old split on every call (0 differences)
- `347e71a9c` alife_first_id_of_section_native(section): the lowest object id with that section name, for the neXt-Ray performance patches mod (story_objects.get_story_se_item scans 65534 ids through luabind)
- `e31807c62` Lua global lookups that miss: every name known to have no script file is kept (was only the last one), until a file is added to the file index (FS.files_added). Every global that doesn't exist goes through auto_load; in the Cordon village ~40 different names per frame (callback names, mods' optional globals) alternated, so each went to update_path + the file index: 0.29 ms per frame (two alternating misses 2.4 us vs 0.1 us for a repeated one)
- `1704cea2b` alife_object for ids without an object returns nil through a native existence check (alife_object_exists_native): GAMMA's mods scan all 65534 ids on every load; performance patches: Dynamic Anomalies' due times cached next to the closures, cover cache slices between grid snaps
- `620d87098` Visual shader set again with the same shader and texture: nothing to do (3DSS re-applies them on every slot change, 63 calls and 1.4 s per load); neXt-Ray performance patches mod: Dynamic Anomalies' timed update closures through one dispatcher, Useful Idiots' emission cover cache built over the first frames
- `4d2135265` Script engine: Lua functions looked up by name with a direct table lookup instead of walking the table
- `9da651447` _g_patches: r_value_ex called as a method (the function taken from the class table fails when called)
- `b9fad43e7` r_value_ex: status and an out value (like r_line) instead of returning a luabind::object
- `47fde8114` axr_main: remove the garbage collector experiment (no measurable gain at pause 400, stopping it ran out of memory)
- `b064e5851` axr_main: lua_gc_pause_on_load experiment as setpause 400 instead of stopping the collector (that ran out of memory)
- `d2ff0849e` axr_main: experiment lua_gc_pause_on_load (marker), garbage collector paused while the scripts load
- `ea2134f7e` _g_patches: str_native_check mode compares the native and Lua trim/str_explode on every call
- `67ea59649` _g_patches: trim and str_explode through the engine's native versions
- `571df9ffd` Native trim and str_explode for _g.script, load profiler in axr_main

### neXt-Ray: loading, level transitions and the file system

- `258801540` Loads without "press any key" (keypress_on_start 0): the loading screen counts as dismissed (on_loading_screen_dismissed, crash saves enabled). Scripts start their work on that callback: Interaction Dot Marks never scanned, no use prompts or marks
- `87575c8e6` Level changes behind a black screen (fade_transitions, on by default): the screen fades to black before a level changer travels, the load and its precache frames show black instead of the loading screen, no "press any key" (its script callbacks still run), then the new level fades in. Loads of saved games keep the loading screen
- `ba7728ea8` Space restriction borders: vertices more than a cell outside the shape's bounds skipped before the inside tests (iterate_vertices walks whole rows of the level between the two corners). The same borders (checked on 1200+ restrictors), 0.33 -> 0.03 s per transition on macOS
- `72b7264a5` Script chunk cache: a script file whose size and modification time on disk are those it was compiled from (archived: its place in the archive) loads its bytecode without reading the file. ~500 loose script files per level load through Proton/Wine and MO2's virtual file system: scripts loaded 2.55 -> 2.33 s on the Steam Deck, main thread file opens 1100 -> 150 per transition on macOS
- `efa5e01ad` Ini texts parsed from memory (objects' custom data, spawn_ini) parsed once per text and path, then copied: each CInifile keeps its own data, scripts can change it. ~19.5k parses on every level load, mostly the same few texts: 0.46 -> ~0.06 s per transition on macOS
- `ed5fe3c3b` File list lock: lookups and listings shared, changes exclusive (rescans, registering written files, renames, deletes, archives). Worker threads look files up (textures of a level loading in the background) while the main thread rescans folders (mods list files during a level load), which erases and inserts entries: a lookup crashed in CRender::texture_load during a transition. Register checks its folders without taking the lock again (it runs under the exclusive lock). r_open profiler rows by find, loose file and archive
- `b0bd9bed8` Faster level load: a shader no longer waits for its textures to load to read the bump map name (set in Preload, before the load), 3.8 -> 0.25 s for the shaders of Cordon on macOS, transitions ~11.8 -> ~8.9 s; profiler events in the level load, shader creation and texture load waits
- `a2a5a83e4` File index: its timing and fingerprint only with a test file next to fsgame.ltx (fs_index_serial, fs_index_threads, fs_index_dump or fs_index_stats)
- `213e1b42c` script_chunk_cache: one entry per file and namespace (a file changed during the run replaces its entry instead of leaving the old one), stat_script_load shows the files kept and their bytecode in MB
- `49552a35b` File index: worker threads by the hardware threads, at most 12 (Deck: 8, 25 s); fs_index_dump holds the dump's file name (new files in the game folder go to MO2's overwrite)
- `fa7de36e1` File index: fs_index_dump next to fsgame.ltx writes the whole index to fs_index_dump.txt (measuring)
- `5c486878a` File index: fs_index_threads next to fsgame.ltx sets the number of worker threads (measuring)
- `2e30fe1c2` File index at the game start: fsgame.ltx's recursive folders listed on worker threads ahead of Recurse, which registers them as before (fs_index_serial next to fsgame.ltx: one thread); the index's fingerprint in the log
- `153c1e73f` Script files that didn't change since they last compiled in this run load from their bytecode (script_chunk_cache): same function, source name and line numbers
- `f48c1d9da` Ini reads: line_exist looks the section up once, ini_file:r_value_ex finds the section and its line once (section_exist, line_exist and r_string looked the section up seven times)
- `26ece350f` Level change: the scripts folder listed on a worker thread while the old level is saved and unloaded, axr_main's rescan takes that listing (fs_prefetch_scripts)
- `4bc293b05` Ini section lookups through a hash index (ini_index, 0 binary search, 2 both with a count of differences in stat_script_load); animation cycles by name through a hash of their shared strings; stat_script_load counts Lua string interning (calls, hash chain entries visited)
- `c8f403a19` Faster start: folders inside a folder already listed with its subfolders are not listed again while the file index is built (GAMMA under Mod Organizer listed gamedata up to four times); custom upscaler render scale (r4_upscaler_scale, between the presets, DLSS kept within its range); night vision after the upscaler builds its blur buffers from the upscaled image at output resolution (r4_upscaler_nvg_blur)
- `8955082f5` file_list_open_ex: the scripts folder rescanned at most once per 10 s
- `6108d6b56` Forced rescans: existence check only for names with non-ASCII characters, timing by part in stat_script_load
- `011924251` File list check: directories by their attributes too (rescanning a recursive path dropped its subfolders' loose files)
- `2bec8dad7` Faster script loading: file list rescans, ini reads, r_line by index, native str_explode_lim
- `b1b29afeb` Collision model cache: at most 2 GB, least recently used levels removed first
- `63175bcf6` Unlocalize: the regexes built once, only lines starting with 'local' run them, the file read at once (same output)
- `4bf85e403` Level loads: collision model cache in appdata\cform_cache (keyed by the level's vertices and triangles); rc_silent_level_changers for automated runs; remote_console.sh transition prints the phases' times

### neXt-Ray: performance overlay, profilers and test tools

- `cc8fb038c` Performance overlay: the GPU time estimated where timestamp queries give no time (macOS, D3DMetal: frequency 60, every timestamp 0; the overlay showed GPU n/a): after 30 such results it logs them once and, on DX12, a thread notes when each queue submission's fence completes (Device::StartGpuBusyTimer / GpuBusyMs: a submission busy from its submission or the one before's completion to its own), shown as GPU~ ms. Mac, GAMMA, DX12, FSR performance at 3456x2234: GPU~13.5 ms in a 13.8 ms frame, GPU-bound
- `ec6ad03b8` Camera flights for benchmarks: flight_record <name> records the free camera 10 times a second, flight_play <name> our] flies it at that hour (held 5 s at its start, the weather changed every 20 s, invulnerable) while stat_frame_pacing records it with a part per weather into logs/bench_<time>_<name>_h<hour>.txt (the settings, the notes and per part fps, 1% low, stutters, CPU/GPU); stat_frame_pacing mark/stop/result/note; demo_play ends at the last key instead of flying through the wrap
- `673c2e68c` r4_cull_freeze (debug, not saved): the main view keeps culling from where the camera was when turned on (frustum, sectors, Hi-Z depth tiles, objects' screen size) while the frame is drawn from wherever the camera is: fly out and see what the view draws, for showing occlusion culling
- `535d6c094` Performance overlay: RAM and VRAM lines with the system's use next to the game's (RAM 2.10 GB system 9.8 / 16.0 GB, VRAM with the budget); a graph mode between compact and detailed (compact + the frame graph), also in Video > Advanced
- `3f6ac83af` stat_startup (a file appdata\stat_startup): log lines timed from the start, the time from the process start to the core, and the CPU passes from the file system's start to the main menu as profiler totals; profiler rows for the file index (archives, folder listings, waits for the workers)
- `540a1eaff` Profiler rows for spawning objects online: net_Spawn by object class, CGameObject::net_Spawn parts, zones and space restrictors
- `57f31d6d6` remote_console.sh launch (macOS): waits until the previous game and wineserver have exited before starting the game
- `11d0f19ca` stat_frame_pacing: the message loop before each frame (ms, messages handled; PeekMessage included, where Wine runs the low-level mouse hook behind DirectInput) and the mouse events DirectInput gave the frame, as CSV columns msg_ms, msgs, mouse_events, and a log line comparing frames with and without mouse events. Mac (Wine): 0.43 ms and 2 messages per frame while moving the mouse, a few 6-14 ms PeekMessage hiccups
- `681ea6b93` Test sessions (-remote_console): a hang watchdog (no frame and no log line for two minutes: every thread's stack to $logs$\hang_<time>.txt, the session's kill loses the log's last lines), rc_action <action> <1|0> (an actor action straight to the inventory: a scripted key press can't hold the aim key the game polls); run_string keeps its argument's case (Lua)
- `9bb67d33e` Lua string interning counters removed (stat_script_load): 18 million lookups per level load, 1.17 hash chain entries each, the hash is fine
- `d70190b25` stat_gpu_passes: the whole frame as the outermost scope (FRAME), so what is drawn outside the timed scopes (UI, the present copy) shows
- `0c03b6e31` stat_gpu_passes: FSR's passes (each dispatch, clear and copy under fsr_<pass>), the upscaler mask and evaluate, SSR's and SSFX AO's draws as their own scopes; up to 256 timed scopes per frame
- `2ce8cd1ef` CPU passes: the main thread's wait for the frame's secondary tasks (scheduler, bones, Lua GC step) as its own scope, "Wait for secondary tasks"
- `ce8bb616b` dbg_freeze over vid_restart: the camera kept at the reset and put back after its precache frames (they turn it around and, with no time passing, no object update set it back: only the sky drew); the camera blend change reverted, it was not the cause
- `9c43852ca` dbg_freeze: the camera's far plane, fov and aspect taken as meant instead of blended by frame time (none passes: after vid_restart only the sky drew)
- `0e8b1d912` stat_gpu_passes measures real time: under dbg_freeze game time stands still and the capture never ended
- `523020a98` stat_frame_pacing: queue time and GPU idle measured while recording also with the just-in-time start off
- `b9941dc06` stat_cpu_passes: the shader table switch split into its slot loop and handler loop
- `3ed57eeb1` r4_dbg_main_skip: measuring aid leaving trees, other static or dynamic objects out of the main view
- `6a3c35721` precache_frames default 30 instead of 60
- `8ca132d82` precache_frames (default 60, not saved) to measure the precache frames; scopes in on_register
- `a70cc8fd8` Scopes: reading the A-Life save, server shutdown
- `6269e1b3f` stat_next_load from the level change message, scopes for unloading the old level
- `4d32137db` xrCDB.h: the wait scope only where the profiler is included
- `47369e184` Load profiling: scopes for the script engine restart, object spawning and the main thread's waits for the level; axr_main samples actor_on_first_update by line (marker lua_callback_profile)
- `13e732566` axr_main: lua_profile_load profiles the callbacks of a level load and its first frames (marker appdata\lua_callback_profile), totals
- `1e92f25b1` Script marker files (str_native_check, lua_load_profile) read from disk: getFS()'s file list is from the game's start
- `262eb3daa` Level loads: the memory report at the end of a load only with stat_memory_on_load 1 (~1.4 s per load); stat_next_load profiles the next load including its precache frames
- `ec9ed2769` stat_script_load: also ini loads by file, time and DLTX cache hits
- `864a9a687` Script load timing: each script's own time (nested loads count for themselves); axr_main times loading and on_game_start
- `88911036f` CBackend::Invalidate public: the light shadow cache's copy bypasses the backend
- `e17982396` stat_script_load: time of reading, unlocalizing, compiling and running scripts, slowest files
- `474ffca3a` stat_tex_stream: fill the folder list in a loop (xr_vector has no range constructor)
- `eb0d6ce8d` stat_tex_stream: textures bound for any draw vs never bound, by folder and largest
- `d90ca45e0` stat_tex_stream <seconds>: texture memory if world textures were loaded at the mip level they need
- `68ebf259b` stat_hiz <seconds>: how many static objects an occlusion test against scene depth would cull
- `f93d5e552` profiler_lite: a scope open further up the stack (recursion) adds no inclusive time
- `477ce4ea4` axr_main: callback profiler (lua_profile_start), keep each callback's call order
- `4f6994b5c` stat_tree_batches: object set keyed by address value (robin_hood can't hold const void*)
- `8109b9b07` stat_tree_batches: also count the tree parts (visual objects) drawn per frame
- `04c0a5d16` stat_tree_batches <seconds>: how many tree draws instancing could merge
- `8a47799ab` profiler_lite: time with the CPU time stamp counter
- `dc03e89f7` profiler_lite: scope macro ends with ';', some PROF_EVENT uses have none
- `09a849a2f` stat_cpu_passes <seconds>: CPU time per profiled scope, in normal builds
- `25ce488d9` Remote console: rc_clear, rc_wait_level timeout; remote_console.sh load <save>
- `d34ff9d6f` tools/remote_console.sh: launch the game through Steam and drive the remote console
- `64436dc71` Remote console (-remote_console): run commands from appdata/remote_cmd.txt, report state in remote_status.txt
- `584351fad` Measuring: stat_gpu_passes <seconds>, r4_dbg_shadow_skip
- `67a34dd75` GPU pass markers: sun shadow cascades, post-process effects, scene geometry
- `875284676` Performance overlay: GPU time per render pass
- `cdef13a2e` Performance overlay: average raw per-frame CPU/GPU/engine times, clearer bound detection
- `92996e386` Performance overlay: game RAM usage and system free RAM
- `177fdd72a` Performance overlay: half-second FPS window, start over on menu open/close
- `3989762e9` Performance overlay: average FPS over time windows
- `4c7f4ba15` Performance overlay: build the window in the render pass
- `398ae4e09` Performance overlay: perf_overlay console command and options menu row

### neXt-Ray: gamepad

- `8d97db7d6` Gamepad: X picks up the item the pickup marker shows and lights campfires. It used only when the crosshair's object had an action text, else reloaded; now also on the pickup marker's item, a tutorial waiting for the use key (GAMMA's campfires) or an Interaction Dot Marks mark, and it sends the keyboard's use key, as Dot Marks picks up on that key's release
- `69a40729b` Gamepad: the radial wheel's night vision sector (it did nothing; night vision stays on RB held) is the PDA: it takes the PDA out as the View button does, with the PDA's icon and name, lit while it's in hands. Steam Deck guide: neXt-Ray 0.2.1
- `bdfe5fe36` Gamepad: the radial wheel's buttons chosen in the options (Options > Modded Exes > Controls > Gamepad, a list for A, B, X, Y and the D-pad's four: zzzz_nextray_gamepad's catalog of mods' actions, kept in axr_options.ltx). By default A lowers the weapon, B attaches patches, X opens the skills menu, Y Laser Settings' window, D-pad up the exoskeleton's power, down the suppressor, left companions, right the map; also to choose: quick melee, unload all, unjam, HUD, body health, Hideout Furniture's placement mode, minimap, 3DSS's reticle switch (was on D-pad up)
- `201e59b2d` Gamepad: Beef's NVG by the night vision button held (RB): off, it switches on at once; on, it switches off when released, unless D-pad up or down was pressed meanwhile, which step its brightness up and down (gamepad_nv_script, zzzz_nextray_gamepad's nv_press, nv_release, nv_brightness: the mod's key steps the brightness tapped and switches held 0.25 s, a tap a button's held key can't do)
- `9de6f5e6e` Gamepad: aim held through a reload, an unjam, a weapon's draw or an item's use starts once the weapon is idle again (aim_resume: the trigger's press came while the weapon was busy and was ignored; aim by holding only)
- `f13c3717a` Gamepad layout: R3 the quick melee (GAMMA's custom24), RB tapped twice the weapon's laser (the new action wpn_laser, by zzzz_nextray_gamepad: zzz_bas_laser_control's toggle, as its torch key held does), D-pad down tapped twice wipes the mask (cam_zoom_in), the wheel's A lowers the weapon instead of the quick melee, L3 held no longer the free look (the sprint only). Saved layouts get the new keys where free (layout version 6)
- `50b288771` Gamepad layout: B toggles the crouch (gp_crouch_toggle) and held lies down (the new action prone: the keyboard's crouch + walk, kept by the gamepad as the actor's wished state, gamepad_stance), L3 held the free look, Y tapped twice lowers the weapon (a button's _double key, GP_DOUBLE, within gp_double_time: its tap waits for it), R3 no longer the knife; the reload button presses GAMMA's unjam action on a jammed weapon (gamepad_unjam_action) and the jump button holds Ledge Grabbing's own key (gamepad_key); the wheel's buttons without unjam, unload, lower weapon, grenade throw and free look. Saved layouts get the new keys where free (layout version 5)
- `3ef7c2ed8` Gamepad: one wheel (LB held): its sectors the slots as before, while it's held the other buttons do GAMMA's actions without a button (X unjam, Y unload all, B lower weapon, A quick melee, RB grenade throw, D-pad up the reticle, down the suppressor, left companions, right the map, L3 free look; those whose mod is there), listed beside the ring with their glyphs (D-pad's and L3's on the left, the others on the right); a press does it and closes the wheel, nothing taken out; the actions wheel gone, RB held night vision again (layout 4: a layout saved with the actions wheel gets it back)
- `51324c4f0` Gamepad: an actions wheel (RB held, was night vision: saved layouts move to it) for GAMMA's actions without a button: unjam, quick melee, grenade throw, lower weapon, map, companions, suppressor, unload all, free look (the engine's custom actions the mods' scripts listen to) and 3DSS's reticle switch (its MCM key with its modifier, double tap or hold), those whose mod is there, listed in zzzz_nextray_gamepad.script; the wheels drawn anew: a dark glass ring opening with a zoom and fade, the chosen sector amber and pushed out, the slot in hands marked, the chosen name in the middle, any number of sectors (a wider ring past eight); gp_bind takes keyboard keys (gp_bind gpDPAD_UP_aim kK); gp_aim_slowdown (0 by default): the look slower on a living enemy; menus: the cursor slower over buttons, cells and rows and settling onto one near it when the stick is released, the D-pad stepping to the nearest one in its direction (the list scrolls where there's none; GAMMA's inventory cells given by the script), the right stick moves the PDA's map and the triggers zoom it; an on-screen keyboard while an edit box takes text (in game and in the main menu); the main menu when the gamepad is lost while playing with it; Interaction Dot Marks and Catspaw's other mods name the gamepad's button for a key bound to an action (utils_catspaw_text.bindtext's known version, gamepad_key_prompt)
- `a7ec63aac` Aim held through a reload (aim by holding) aims again when it ends (its press came during the reload and was ignored; a mouse too); gamepad input timed in real time: the game's is 0 while paused, and the stick moved the cursor of the main menu over a level by 0
- `0948be3ea` Gamepad movement: the stick's push sets the speed smoothly (a slower walk below gp_walk_threshold, from the walk's speed up to the run's past it; it jumped from the walk's to the run's), the walk's state once pushed less for 0.15 s (starting and stopping passed through it for a few frames); its direction keys by the eight sectors with some overlap, kept near the centre (a key coming and going as the stick was pushed or sprang back started the actor's lurch of a new direction just before moving and before stopping); the hands' walk and run animations and movement layers at the pace of the stick's speed; camera bob by the stick's speed, its swing's phase advanced by the rate and eased (a switch between walk and run jumped to another point of the swing, keys too)
- `55a323214` DualSense/DS4 gyro aiming, mod cost overlay, DX12 shader pre-compilation, crash reports, tree instancing, next level preload
- `f962036c2` Gamepad (XInput): buttons as keys bound by gp_bind (held and LT + button as their own keys), a STALKER 2-like default layout (use or reload, weapon swap, holster, radial menu on LB held), the left stick moves (walk slower the less it is pushed, run past gp_walk_threshold), the right stick turns like the mouse with a curve and a boost; in menus and dialogs a cursor (A click, X right click, B back, right stick scrolls); a radial menu for the weapon slots and devices; prompts name the pad's buttons while it is in use; rumble on shots and hits; stick rebound past the centre ignored; Options > Modded Exes > Controls > Gamepad; gp_sim for tests

### neXt-Ray: Steam Deck preset

- `ac64116d2` Steam Deck preset also: near sun cascade at 3/4 resolution, anisotropic filtering x8, half the indirect light samples (Deck village_day frozen, GPU per frame: -0.33, -0.18, -0.19 ms; village flight -0.74 ms; sun shafts medium measured at no gain, left out); the VM build and splash sources moved to the private tools repo, the VM build section out of DEVELOPMENT.md
- `3592f093a` Steam Deck preset turned off with no remembered values sets the defaults (it left its own values: r4_sun_smap_scale stayed 1, 0.75, 0.5); a key injected while nothing listens still updates its held state (a stuck gamepad fire after a reload could fire on its own); stat_lua_sample samples every scheduled object's update by name, its thread joined when the level goes (quitting while it ran aborted); stat_frame_pacing writes its recording when the game quits or restarts video, settings taken at its start (the console is gone at quit); quitting during a camera flight no longer sets the time factor of a level that is gone; A-Life update takes the registry's objects per update, no catch-up while paused; a spawn deferred by the frame budget is dropped if its object went offline meanwhile; gp_unbind_all is no longer undone by the layout check; perf wrappers of the simulation register/unregister pass all arguments
- `bf64a198f` Deck preset: sun shafts left as they are (GAMMA's artistic choice)
- `57bef149b` Steam Deck preset: middle and far sun cascades at 3/4 and 1/2 resolution (r4_sun_smap_scale)
- `f682197f4` Options: Steam Deck preset toggle

### neXt-Ray: GAMMA's mods, patched cheaper (scripts and shaders)

- `2d452ff85` GAMMA's shader patches built in: the neXt-Ray performance patches MO2 mod's shaders moved to the engine's gamedata (shaders/nextray/r3), read in place of Screen Space Shaders' files only while those are the exact known version (CRC32 on each patch's first line, files that depend on each other only together, otherwise the mod's file and a log line; copies from the old mod taken as the known version); no MO2 step (the Deck had the mod off: ~1.0-1.5 ms more GPU per frame); install empties the old mod, the dev build no longer packages it
- `aacbaafbf` Patch mod: terrain layers of weight 0 no longer fetch their height either (Deck village flight: terrain 1.4 -> 1.05-1.1 ms, with the patch mod 2.3 -> 1.1 ms); r4_gpu_passes_split 1: stat_gpu_passes times static geometry and shadow maps per pixel shader; D3D12 timestamp queries 4096 -> 16384 (the GPU pass profiler takes 1024 scopes a frame)
- `922a68070` neXt-Ray performance patches: zzzz_nextray_load doesn't close the reader again (getFS():r_close takes IReader*& and throws from Lua: fatal error at the first load, Deck test)
- `925c5783d` neXt-Ray performance patches: zzzz_nextray_load closes the script file it reads for the source check
- `915a96844` r4_shader_patches 0x400 on by default (0xDFF): SSR night village 1.24 -> 0.92 ms (gloss 0.70 -> 0.09, march 0.24 -> 0.53), frame 16.34/16.54/16.39 -> 16.09/16.12/16.09 ms; day SSR 1.02 -> 0.79 ms (frozen, alternating, vid_restart each). Image (day, 4+4 screenshots after vid_restart): same-variant pairs 75.1% of pixels differ by 1.82 levels, cross pairs 75.0% by 1.83; mean signed difference per screen cell at most 0.16 levels
- `c35bd7fb1` Patch mod, SSR 0x400: the patched reflection function always called (a flag picks the lazy sky), not inside a branch: the ray march's blue noise tap takes implicit gradients, fxc rejected it inside flow control (X4014, the game stopped at vid_restart)
- `7596d31fc` r4_shader_patches 0x400 (off by default until measured), patch mod: the SSR pass takes the sky reflection itself where its result uses it (terrain without a full-fade hit, rays without a hit that pass the sky), as the gloss pass stores it (8 bit); the gloss pass then writes none. Engine: sky cube maps bound for the SSR pass (sampler left to the default state, as for the gloss pass), nextray_ssr_sky marks it
- `95c28d2b9` r4_shader_patches 0x800 on by default (0x9FF): SSR gloss pass night village 1.69 -> 0.71 ms, frame 18.35/18.44 -> 17.41/17.59 ms; day 0.865 -> 0.465 ms, frame 17.06/17.13/17.16 -> 16.81/16.80/16.87 ms (frozen, alternating, vid_restart each). Image: patched vs original 29% of pixels differ by 1.2 levels on average, original vs original after vid_restart 43% by 1.7 (night); day 76.5% vs 78.7%. A user.ltx with r4_shader_patches 511 keeps it off
- `79ce24977` Revert the depth copy (r4_shader_patches 0x400): SSS shadows -0.07 ms, SSS extra lights -0.02, SSR march -0.01, AO blur 0, the copy +0.04: night village frame within noise (18.72/18.96/18.95 vs 18.93/18.78/18.87 ms, frozen, alternating). The marches are not bound by their taps' bytes
- `ef37b59cb` r4_shader_patches 0x800 (off by default until measured), patch mod: SSR gloss pass samples the weather's two sky cube maps (mip 0, 1.2-1.7 ms of the pass) only where ssfx_ssr.ps uses them: not where the stored gloss alpha is 0, nor 1..5 (unmarched, <= 0.02) off terrain, where the SSR result is the sky times 0; only at full SSR resolution (ssr_setup now set for the gloss pass), where the SSR pass reads the target at texel centers. 0x400 also for the AO blur's depth taps
- `09eef58d4` r4_shader_patches 0x400 (off by default until measured): the G-buffer's view depth (rt_Position.z, 16 bit float) copied into rt_nextray_depth (16 bit float) once the G-buffer is complete, bound as s_nextray_depth wherever s_position is; patch mod: SSR and SSS (direct, extra lights) ray march depth taps read it (NEXTRAY_DEPTH from the engine, NEXTRAY_DEPTH_MARCH in those shaders): the same values at a quarter of the bytes per tap. Latched at start and vid_restart with the shaders it changes
- `242f3855b` neXt-Ray performance patches: cover cache slicing fixed (the timer restarted after a yield never yielded again), 2 ms per frame; 3DSS marker normalizations held during a load and done once per weapon at its end; benchmark helper

### neXt-Ray and upstream: engine fixes

- `b8e7cf0d4` A level's console Lua (run_string) no more cut at about 235 characters (CScriptThread's buffer: 256 with its wrapper; 4096 as outside a level); no switch to CoP's multiplayer menu (Anomaly's start dialog has none: MCM's main menu takes Dispatch(2) for it and calls a method the engine doesn't have, a crash after a failed multiplayer start). Multiplayer, checked on the Deck in GAMMA: a client takes an item off the ground (the server's ownership, on both sides)
- `6ce524be6` min heap rebuild fix
- `b89e94092` add GetDeviceRemovedReason logging to dx10Texture.cpp
- `8d76af5aa` fix: publish CFORM arrays before the async tree build
- `88a6b24f2` xrGame: remove unused 24KB terrain registry from CALifeGraphRegistry
- `984da07f5` 04459cdaf9665857a2353351ac8bd928d12306a8 Optimize particle loading with memory reservation
- `d43452a11` Fix use-after-free in vid_modes_string (get_resolutions)
- `226f8e947` fix(imgui): size the InputText buffer to capacity before the ImGui call
- `fd32e15af` Clear mapLOD on traverse, fixes LOD list leak in sun cascades
- `01ea5fe46` Fix B3: snapshot m_textures under creationGuard before iterating
- `81624d327` Address crash xr_collide_form.cpp (263): CCF_Skeleton::_RayQuery
- `b925e6ee4` Cancelled pending particle callbacks in place instead of erasing them
- `8fdaa71cf` Synchronized concurrent access in bullet manager and particle system
- `5887fbe46` post merge fixes
- `e83cab320` fix ui caption statics race
- `c41954338` Fix B7: share the open-file-tracking lock across calls
- `b08729f55` CCharacterPhysicsSupport::ActivateShell more info on error
- `f1371d461` Initial azazel net fix commit
- `5a94681a7` fix crash memory_manager.cpp (329): CMemoryManager::remove_links
- `e14cb028e` fix CPatrolPoint::load_from_config
- `64d00c3b6` alife: guard against _SPAWN_ID(-1) in spawn graph traversal
- `19d52aabd` Log: one printer at a time (the log thread, and the main thread when closing the log or in immediate mode), the empty check with the pop. Both printing took the last record between one's empty check and its pop: pop on an empty queue, and the game hung at its exit at 100% CPU writing the log. A message is queued and printing started outside the queue lock (lock order: printing, then the queue)
- `2b30b7aac` ISpatial_DB: Unregister and Move check node_ptr again under the lock (another thread may have removed the object meanwhile, crash in ISpatial_DB::remove)
- `222a9a35c` macOS level change hang: GPU memory tickets released without a lock (D3DMetal releases resources from its own threads, where taking the list lock hung the game), dead tickets pruned under the lock later; the loading screen drawn only from the main thread (the level loads on a worker)
- `c9106352c` Fixes from code review

### neXt-Ray: options menu, splash and UI

- `df8430647` Icon: the radiation trefoil on a black disc, the blades and the centre showing the splash's Chornobyl scene (next-ray-engine-tools splash/make_icon.py)
- `cf8a30217` Video > Basic: the upscaler, frame generation and HDR rows before GAMMA's lighting button, the page's last row (its row is shorter than the button: the Upscaler row was drawn over it)
- `1b9a0cf00` Start splash of the DX11 exe reads x64 / DX11
- `7f3cd6df6` Start splash: the background is a picture of the Chornobyl NPP and its sarcophagus
- `60ff40ffe` Start splash: neXt-Ray x64 / DX12 over a picture of the Zone with the S.T.A.L.K.E.R. Anomaly logo, rounded corners
- `1848d2e06` ImGui scaled to the back buffer when the window's client area has another size: ImGui works in client coordinates (its mouse input) but draws into the back buffer, so under Wine on macOS (client 2304x1296, back buffer 3456x2234) its windows sat in the top-left part of the screen and too small. Same size (Windows, Deck): unchanged
- `693df93e9` Options: rows of console commands the running exe doesn't have are left out (an older exe with this script, e.g. no r4_dlss_preset)

### neXt-Ray: documentation, builds and CI

- `845d85db4` Steam Deck guide: neXt-Ray 0.2.2
- `c0418ade9` Release notes as 0.2.0's were edited on GitHub: install, the pdb zip, not part of GAMMA, credits
- `067f3a1f9` Steam Deck guide: rename the Steam entry from ModOrganizer; Protontricks' installers want their licenses accepted; the DX12 entry copies Binary and Start in from the DX11 one, with Force load libraries and the application's icon checked; launch options for the LCD and the OLED (DXVK_HDR=1) Deck
- `8079fc08b` README's upscaling: DLSS on Linux needs PROTON_ENABLE_NVAPI=1 in the Steam launch options
- `bfdf852c7` A Steam Deck guide (docs/steam-deck/README.md): GAMMA with stalker-gamma-cli, the Steam entry on Proton Experimental, Protontricks' libraries, neXt-Ray, the DX12 exe from Steam's launch options, updating, uninstalling; README's Install links to it
- `f11035da3` neXt-Ray's version (src/xrCore/nextray_version.h, "dev" outside releases): the release workflow writes the tag's version there before it builds; the main menu shows "neXt-Ray 0.2.0" (a dev build: "neXt-Ray dev, <build date>"), the log and crash reports name it, Lua get_nextray_version(); get_modded_exes_version() (the build date mods compare) unchanged. The release notes say it's for GAMMA's main branch, not GAMMA dev2
- `17263050a` README: the loading section's heading names faster game startup
- `9fb70b0dc` Workflows: actions on Node 24 (checkout v7.0.1, setup-msbuild v3, configure-pagefile v1.5, upload-artifact v7.0.2, download-artifact v8.0.2, action-gh-release v3.0.4); docs/DEVELOPMENT.md removed, README has a short remote console section
- `146d33e0a` README's install: move bin\AnomalyDX11AVX.exe and the gamedata folder into a backup (GAMMA keeps its engine's scripts and shaders loose in Anomaly\gamedata, and loose files override the release's db0); after a GAMMA update delete the new gamedata folder; uninstall deletes the DX12 exe and the db0 and puts both back; the release notes say the same
- `2305590e8` Release workflow: a tag v<version> builds both AVX exes (DX11, DX12) with their crash report symbols and packs them with the DLSS and XeSS DLLs and the engine's gamedata as neXt-Ray-<version>.zip (the Anomaly folder's layout, as README's Install says) and the pdb zip into a draft release (release.yml, dev-build.yml's build steps); the old upscaling release workflow removed (gamma-release.yml)
- `7b9be52f8` README: an install section (backup, extract, the DX12 entry in Mod Organizer, after a GAMMA update, uninstall); the gamepad section with the rebinding line, the radial wheel's screenshot and the default layout as a picture; a performance overlay section with its screenshot; faster loading named with the transitions (launch to a loaded save ~150 s against ~76 s); a Steam Deck gameplay video in the preset's section (its picture links to YouTube)
- `e2030599c` README: a Steam Deck preset section (the switch in Video > Advanced and what it lowers); FEATURES.md names the same place and settings
- `60363f269` README's engine comparison image: the table ends at VRAM (the top of the removed RAM row showed at the bottom)
- `a4a5b5a5c` README: DX12 as the main renderer, DX11 mentioned last (included for older PCs, some of the updates, no frame generation or XeSS)
- `c3252981c` README: the fork point named (Modded Exes MT-TEST 2026.5.15, GAMMA 0.9.5's engine, all-in-one-vs2022-wpo-mt 3d4dcca5)
- `911419710` README: texture streaming's saving as a ratio (about 2.5x less video memory, by location; 9.89 against 3.63 GB in the comparison below) instead of one place's 6.25 -> 2.6 GB
- `928f83c3b` README: General optimization with a comparison of the same place on GAMMA's engine and on neXt-Ray (the screenshots, their overlays enlarged, a table: FPS 93 -> 114, 1% low 50 -> 63, CPU 9.74 -> 6.74 ms, draw calls 4904 -> 2431, VRAM 9.89 -> 3.63 GB)
- `91fdb4afa` README: the level transition comparison under Faster level transitions (GAMMA's engine 28.7 s, neXt-Ray 12.8 s, side by side with timers from the fade to black): a GIF linked to the video (docs/img)
- `406acfa81` README: gamepad, in progress
- `cfd20a4dd` README: level transitions up to 2.7x faster, no loading screen
- `10359869b` README: DX11 still gets updates
- `28ef14a69` README: compatibility: mods that work with GAMMA work with neXt-Ray, mods with their own exes (xrRazom) don't
- `ecd542e37` Docs rewritten: README short and plain (DirectX 12, upscaling, frame generation, texture streaming, general optimization, faster level transitions), FEATURES.md a short list of the features with their console commands and defaults (the defaults from the code), DEVELOPMENT.md with DX12 as the main renderer and DX11 kept for older PCs, the XeSS SDK in the build steps, the branches
- `064e6da1e` README: the highlights as six simple blocks (DirectX 12, upscaling, frame generation, texture streaming, general optimization, fade to black transitions) with places for before / after screenshots and the transition video; the details stay in FEATURES.md. Ko-fi badge, FUNDING.yml (GitHub's Sponsor button)
- `3fe54fca9` FEATURES: the specific characters' XML index
- `05a53c5c5` Faster VM builds: LuaJIT's files generated only when missing and unchanged ones keep their timestamps (a build without changes no longer relinks both exes), build.sh --quick builds without LTCG in its own checkout on the VM (a one-file change 47 s instead of 16 min, for test builds only); CPHItemList<CPHUpdateObject>::iterator instantiated explicitly (unresolved without LTCG)
- `35328822a` vm-build: install to any game folder, local or over SSH (--install-to user@host:/path, repeatable); --deck installs to the Steam Deck (NEXTRAY_DECK). Targets are checked before the build
- `6371d3499` Local builds on a Windows VM: tools/vm-build/build.sh pushes a snapshot of the working tree (uncommitted and untracked files included) over SSH and runs build.ps1 there, the dev build CI's steps (DLSS SDK, FSR shaders, msbuild DX11-AVX, optional package); --fetch copies the exes back, --install puts them, gamedata and the MO2 mod into the game folder (NEXTRAY_GAME)
- `5a0d6ab88` Dev build: the neXt-Ray performance patches MO2 mod in the artifact (mods/neXt-Ray performance patches), it goes with the exes
- `8de7d8095` Dev build on pushes to master too (the private repo's main branch)
- `cf18e4747` Dev build: projects in parallel (msbuild /m), debug symbols as a separate artifact
- `42a088f2c` GAMMA release: one zip with the exes and the options menu files, credits in the release notes
- `f9db5202e` GAMMA release workflow: start from a version tag
- `fe1c3e55f` Remove docs, add GAMMA release workflow (DX11 and DX11-AVX, draft release)
- `aa9c638e8` docs: upscaling doc covers DLSS and FSR 3.1, new console settings
- `a24c7e651` docs: DLSS version, presets, requirements and settings
- `4b844cc6f` docs: TODO for in-game performance overlay
- `127fdcdde` CI: add fast DX11-AVX dev build workflow for dlss-* branches

### neXt-Ray: development branch merges

- `e2a6dce96` Merge remote-tracking branch 'origin/archive/dlss-dx12'
- `91ea832f8` Merge dlss-fsr (GAMMA Upscaling 0.1.2) into master
- `384eb412b` Merge remote-tracking branch 'origin/dlss-deck' into dlss-dx12
- `98a4df093` Merge remote-tracking branch 'origin/dlss-gpu' into dlss-test
- `39f992e58` Merge remote-tracking branch 'origin/dlss-deck' into dlss-transitions
- `68c4dfc7b` Merge remote-tracking branch 'origin/dlss-deck' into dlss-dx12
- `f3b66ab1d` Merge remote-tracking branch 'origin/dlss-deck' into dlss-dx12'
