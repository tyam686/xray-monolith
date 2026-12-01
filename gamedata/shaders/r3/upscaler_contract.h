#ifndef NEXTRAY_UPSCALER_CONTRACT
#define NEXTRAY_UPSCALER_CONTRACT 1
// The upscaler shader contract (from brodrigz's upscaler-adjacent work, on this engine's constants).
// upscaler_params: x 1 while the upscaler runs (0 without one), y render width, z render height, w reserved.
// The engine supplies the upscaler's own scale; keep SSS vectors in their current-minus-previous UV convention.
uniform float4 upscaler_params;
// The raster jitter in UV: xy this frame, zw the frame before (all 0 without an upscaler). Shaders that read the
// previous frame's scene reproject by zw - xy: the upscaler removed the jitter from its output
uniform float4 upscaler_temporal_jitter;
bool upscaler_active() { return upscaler_params.x > 0.5f; }
float2 upscaler_history_offset() { return upscaler_temporal_jitter.zw - upscaler_temporal_jitter.xy; }
float2 upscaler_reproject(float2 uv) { return uv + upscaler_history_offset(); }
#endif
