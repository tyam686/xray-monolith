Upscaler shader pack (brodrigz 1.0.3 + m1RAGE5's original DLSS-FSR3 compat patch,
adapted to this engine's upscaler contract)

These are the gamedata-side halves of the upscaler-adjacent work. The engine-side
halves (the late passes, the sunshaft mask blend, the volumetric hold-back, the rigid
motion vector fix, the SSFX AO/IL clamp) are already in the engine; these shaders
replace the matching files of SSS 23.5, Atmospherics RC8.x, Glossy Puddles and Beef's
NVGs so they sample, dither and move correctly while DLSS / FSR / XeSS runs.

Install: copy the gamedata folder from the variant folder that matches your mods
over your Anomaly/gamedata (or pack it as an MO2 mod with high priority over SSS).

Which variant:
- gamedata/ at the root: Atmospherics RC8.x + Glossy Puddles v2.7 (the target setup).
  deffer_impl_flat.ps carries Glossy Puddles' ripples with SSS motion vectors, and the
  volumetric combine keeps the beam noise moving so the upscaler averages it out
  instead of baking it in as static grain.
- atmos_rc82/: Atmospherics RC8.2's atmos_hud_mtl.h and screenspace_shadows.h; their
  per-frame dither noise is re-seeded while upscaling (ssfx_upscaling) so the shafts and
  shadows do not shimmer into patterns.
- sss235/: Screen Space Shaders 23.5's own deffer_impl_flat.ps variant (no Glossy
  Puddles ripples).
- glossy_puddles_sss/, glossy_puddles_pbr/: the Glossy Puddles variants of 2.3 lineage.
- better_beefs/ (+ better_beefs_atmos_rc82/): Beef's NVGs night_vision.h, pp_blur.ps and
  combine_2_naa.ps so the NVG image works at output resolution after the upscaler.

Not included, on purpose: brodrigz's particle.vs / particle-clip.vs / deffer_grass.vs /
lmape.vs / vert.vs / wd_body.vs were written for his jitter-in-the-matrices renderer;
this engine jitters in the shaders' own constants (ssfx_jitter feeds the upscaler's
jitter) and patches the grass and lens shaders in memory, and particles and laser
beams now draw after the upscaler (r4_upscaler_fx_late), aligned by construction.
Installing those files here would move them off the reconstructed image.

Credits: brodrigz (the upscaler-adjacent shader work, compatibility patch 0.72),
m1RAGE5 (the original DLSS-FSR3 compatibility patch), Redotix99, Andtheherois and
party50 (3DSS lens shaders), the SSS team (Screen Space Shaders), AtmosTeam
(Atmospherics), the Glossy Puddles and Beef's NVGs authors.
