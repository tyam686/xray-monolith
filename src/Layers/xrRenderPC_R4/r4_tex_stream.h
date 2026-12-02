#pragma once

// Texture streaming, measuring step. stat_tex_stream <seconds>: for every texture the main view's world objects
// draw, the largest size it is seen at on screen (the object's projected diameter, the texture assumed to span it
// once), and from that the mip level it needs. The log gets the textures' memory as loaded now and at the needed
// levels, how many would be sharper than now, and the texture memory no world object used in the measurement.
namespace tex_stream
{
        void start_stats(float seconds);
        void frame_begin();
        // A main view world object drawn with this pass. ssa: its radius squared over its distance squared
        void note_draw(const STextureList* textures, float ssa);
        // Any texture bound for any draw (world, grass, LODs, sky, HUD, UI)
        void note_bound(CTexture* T);
}

// MM-Engine-style texture residency (r4_tex_res_*): textures fall into classes by their path
// (tex_residency.ltx, built-in defaults otherwise). Weather- and weapon-class textures stay whole
// once streamed (their cvars), so weather cycles and first-person weapon detail don't pop back to
// the small versions after the keep time. A VRAM budget (r4_tex_res_budget_mb, 0 off) demotes the
// least recently used whole streamed textures back to their small versions until the textures fit
// again (the pressure pass, r4_tex_res_pressure_batch per sweep). tex_stream_restore requests every
// small streamed texture whole again. r4_tex_stream_swap_mb caps the whole-texture bytes swapped in
// per frame, so a burst of finished background loads doesn't hitch one frame.
namespace tex_residency
{
        // A texture of one of the classes exempt from demotion (weather or weapon, their cvars on)
        bool exempt(LPCSTR name);
        // The texture VRAM in use (gpu_memory totals), 0 when unmeasured
        u64 textures_vram();
        // tex_stream_restore: every streamed texture that went back to small is requested whole again
        void restore();
}
