#pragma once

// NVIDIA Reflex (r4_low_latency, from Quark Engine's dx10LowLatency): the driver paces the frame and gets the
// marker flow (input sample to present), so it can keep the render queue short and the input latency low.
// 0 off, 2 Reflex, 3 Reflex + boost (lets the driver raise clocks above the base boost). All calls: main thread.
#if defined(USE_DX11) && !defined(USE_DX12)
namespace low_latency
{
	// Before the frame's input and update: the driver's sleep point, then the simulation markers
	void frame_begin();
	// The frame's render starts
	void render_begin();
	// Around Present
	void present_begin();
	void present_end(bool presented);
	// Device reset/destroy and engine shutdown
	void device_destroyed();
	// Whether Reflex is active (NvAPI initialized and a mode picked)
	bool reflex_active();
}
#else
// D3D11 only: nothing calls these in the other renderer builds
namespace low_latency
{
	inline void frame_begin() {}
	inline void render_begin() {}
	inline void present_begin() {}
	inline void present_end(bool) {}
	inline void device_destroyed() {}
	inline bool reflex_active() { return false; }
}
#endif
