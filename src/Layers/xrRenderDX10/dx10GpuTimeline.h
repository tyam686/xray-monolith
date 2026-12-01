#pragma once

// GPU timestamps of every PIX_EVENT scope, drawn as a timeline in an ImGui window beside the device's frame stats
#if defined(USE_DX12)
// The D3D11 timestamp-query timeline runs on the DX11 renderers only; stubs keep the call sites for the DX12 exe
namespace gpu_timeline
{
constexpr u32 no_scope = u32(-1);

inline void frame_start() {}
inline void frame_end() {}
inline void frame_presented() {}
inline u32 scope_begin(LPCWSTR) { return no_scope; }
inline void scope_end(u32) {}

inline void open(LPCSTR) {}
inline void toggle_freeze() {}
inline void request_log() {}
inline void destroy() {}
}
#else
namespace gpu_timeline
{
constexpr u32 no_scope = u32(-1);

void frame_start();
void frame_end();
void frame_presented();
u32 scope_begin(LPCWSTR name);
void scope_end(u32 scope);

// Opens the window, on the overview, cpu or gpu tab when one is given
void open(LPCSTR tab);
void toggle_freeze();
void request_log();
void destroy();
}
#endif
