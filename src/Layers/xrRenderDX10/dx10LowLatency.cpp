#include "stdafx.h"
#pragma hdrstop

// NVIDIA Reflex through NVAPI is D3D11 only (the D3D12 path has no NVAPI sleep here)
#if defined(USE_DX11) && !defined(USE_DX12)

#include "dx10LowLatency.h"
#include "../xrRender/HW.h"
#include "../xrRender/xrRender_console.h"

#include <nvapi.h>
#include <atomic>

// NVIDIA Reflex through NVAPI (from Quark Engine's dx10LowLatency, on this engine's frame flow). By default DXGI
// queues up to 3 frames, so at the GPU limit the input waits for all of them. Reflex moves the pacing into the
// driver: it sleeps before the frame's input and gets the marker flow (simulation, render submit, present), so the
// render queue stays short and the frame the input lands in is the one that goes out. Boost additionally lets the
// driver raise clocks above the base boost while a frame is in flight.
namespace
{
	enum { mode_off, mode_on, mode_reflex, mode_reflex_boost };

	ID3D11Device* applied_device = nullptr;
	u32 applied_mode = mode_off;
	bool reflex_active_state = false;
	bool nvapi_loaded = false;
	bool frame_open = false;
	bool render_open = false;
	NvU64 frame_id = 0;

	void send_marker(NV_LATENCY_MARKER_TYPE type)
	{
		NV_LATENCY_MARKER_PARAMS params = {};
		params.version = NV_LATENCY_MARKER_PARAMS_VER;
		params.frameID = frame_id;
		params.markerType = type;
		NvAPI_D3D_SetLatencyMarker(HW.pDevice, &params);
	}

	void apply_settings()
	{
		// r4_low_latency: 0 off, 2 Reflex, 3 Reflex + boost (1 is this engine's own frame pacing, not used here)
		u32 mode = mode_off;
		if (ps_r4_low_latency == 2)
			mode = mode_reflex;
		else if (ps_r4_low_latency == 3)
			mode = mode_reflex_boost;

		if (HW.pDevice == applied_device && mode == applied_mode)
			return;

		const bool was_active = reflex_active_state;
		applied_device = HW.pDevice;
		applied_mode = mode;
		reflex_active_state = false;
		frame_open = false;
		render_open = false;

		if (mode == mode_off && !was_active)
			return;

		if (!nvapi_loaded)
		{
			// A non-NVIDIA driver or a missing library fails here once and Reflex stays off
			if (NvAPI_Initialize() != NVAPI_OK)
			{
				Msg("* NVIDIA Reflex: not available on this system (no NVIDIA driver via NVAPI)");
				nvapi_loaded = true; // do not ask again with this driver
			}
			else
				nvapi_loaded = true;
		}

		NV_SET_SLEEP_MODE_PARAMS params = {};
		params.version = NV_SET_SLEEP_MODE_PARAMS_VER;
		params.bLowLatencyMode = mode != mode_off;
		params.bLowLatencyBoost = mode == mode_reflex_boost;
		params.minimumIntervalUs = 0; // this engine has no own frame limit wired in; the driver only paces
		const NvAPI_Status status = NvAPI_D3D_SetSleepMode(HW.pDevice, &params);
		reflex_active_state = mode != mode_off && status == NVAPI_OK;
		if (mode != mode_off && !reflex_active_state)
			Msg("! NVIDIA Reflex: the driver refused the sleep mode (NVAPI status %d), it stays off", int(status));
		else if (reflex_active_state)
			Msg("* NVIDIA Reflex: %s", mode == mode_reflex_boost ? "on, with boost" : "on");
	}
}

namespace low_latency
{
	bool reflex_active()
	{
		return reflex_active_state;
	}

	void frame_begin()
	{
		apply_settings();
		if (!reflex_active_state || frame_open)
			return;
		frame_open = true;
		render_open = false;
		NvAPI_D3D_Sleep(HW.pDevice);
		++frame_id;
		send_marker(SIMULATION_START);
	}

	void render_begin()
	{
		if (!reflex_active_state || !frame_open || render_open)
			return;
		send_marker(SIMULATION_END);
		send_marker(RENDERSUBMIT_START);
		render_open = true;
	}

	void present_begin()
	{
		if (!frame_open)
			return;
		send_marker(RENDERSUBMIT_END);
		send_marker(PRESENT_START);
	}

	void present_end(bool /*presented*/)
	{
		if (!frame_open)
			return;
		send_marker(PRESENT_END);
		frame_open = false;
		render_open = false;
	}

	void device_destroyed()
	{
		if (reflex_active_state || applied_mode != mode_off)
		{
			// Off before the device goes, so the driver does not pace a dead swap chain
			NV_SET_SLEEP_MODE_PARAMS params = {};
			params.version = NV_SET_SLEEP_MODE_PARAMS_VER;
			params.bLowLatencyMode = false;
			NvAPI_D3D_SetSleepMode(HW.pDevice, &params);
		}
		reflex_active_state = false;
		frame_open = false;
		render_open = false;
		applied_device = nullptr;
		applied_mode = mode_off;
	}
}
#endif // USE_DX11 && !USE_DX12
