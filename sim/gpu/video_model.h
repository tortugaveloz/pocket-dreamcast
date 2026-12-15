// video_model.h: the sync generator and the frame-buffer read-out as docs/gpu.md 5g defines them, a pixel enable at a
// time. The picture is read from the video memory directly (no FIFO, no bursts): what the hardware must show whenever
// it does not report an underflow.
#pragma once
#include <cstdint>
#include <cstring>

struct VideoModel {
    const uint8_t *vram = nullptr;              // 8 MiB, by the address in the 32-bit view
    // registers (reset values as the RTL)
    uint32_t border = 0, fb_r_ctrl = 0, sof1 = 0, sof2 = 0, fb_r_size = 0;
    uint32_t hbl_int = 0x031D0000, vbl_int = 0x00150104, spg_ctrl = 0, spg_hblank = 0x007E0345, spg_load = 0x01060359,
             spg_vblank = 0x00150104, spg_width = 0x07F1933F, vo_ctrl = 0x108, startx = 0x9D, starty = 0x00150015;
    bool pol = false;
    // pixel enable
    unsigned acc = 0; bool ph = false, ce = false;
    bool wr_pending = false; uint32_t wr_a = 0, wr_d = 0;
    // position and state
    unsigned hc = 0, vc = 0, lc = 0, cnt = 0;
    bool field = false, vnew = false, hbl = false, vbl = false, vbl_l = false, ls_q = true;   // (vbl_l: the picture's V-blank of the line, ls_q: this pixel is the line's first)
    bool armed = false, vact = false, lact = false, ldone = false, pdp = false;
    uint32_t la = 0; unsigned lines = 0, k = 0; bool rep = false;
    // outputs of the last tick
    bool pde = false; unsigned pdn = 0;
    bool o_hs = false, o_vs = false, o_de = false, o_field = false, o_il = false, o_vin = false, o_vout = false, o_hbi = false;
    bool o_pic = false;                         // the pixel came from the frame buffer
    uint32_t o_rgb = 0, o_status = 0;

    void write(uint32_t off, uint32_t d) { wr_pending = true; wr_a = off; wr_d = d; }      // takes effect at the next clock()
    void apply(uint32_t off, uint32_t d) {
        switch (off) {
            case 0x040: border = d & 0xFFFFFF; break;
            case 0x044: fb_r_ctrl = d; break;
            case 0x050: sof1 = d; break;
            case 0x054: sof2 = d; break;
            case 0x05C: fb_r_size = d; break;
            case 0x0C8: hbl_int = d; break;
            case 0x0CC: vbl_int = d; break;
            case 0x0D0: spg_ctrl = d; break;
            case 0x0D4: spg_hblank = d; break;
            case 0x0D8: spg_load = d; break;
            case 0x0DC: spg_vblank = d; break;
            case 0x0E0: spg_width = d; break;
            case 0x0E8: vo_ctrl = d; break;
            case 0x0EC: startx = d & 0x3FF; break;
            case 0x0F0: starty = d; break;
        }
    }
    // one clock edge: the pixel enable the hardware shows after it
    void clock() {
        unsigned s = acc + 27; bool t27 = s >= 100;
        ce = t27 && (((fb_r_ctrl >> 23) & 1) || ph);
        acc = t27 ? s - 100 : s;
        if (t27) ph = !ph;
        if (wr_pending) { apply(wr_a, wr_d); wr_pending = false; }
    }
    unsigned depth() const { return (fb_r_ctrl >> 2) & 3; }
    unsigned npix() const {
        unsigned w = (fb_r_size & 0x3FF) + 1;
        return depth() < 2 ? 2 * w : depth() == 2 ? (4 * w) / 3 : w;
    }
    uint8_t by(uint32_t a) const { return vram[a & 0x7FFFFF]; }
    uint32_t pixel() const {
        uint32_t a = la * 4; unsigned c = (fb_r_ctrl >> 4) & 7;
        if (depth() >= 2) { a += (depth() == 2 ? 3 : 4) * k; return by(a) | by(a + 1) << 8 | by(a + 2) << 16; }
        a += 2 * k; unsigned p = by(a) | by(a + 1) << 8;
        if (depth() == 0) return ((p >> 10 & 31) << 3 | c) << 16 | ((p >> 5 & 31) << 3 | c) << 8 | ((p & 31) << 3 | c);
        return ((p >> 11 & 31) << 3 | c) << 16 | ((p >> 5 & 63) << 2 | (c & 3)) << 8 | ((p & 31) << 3 | c);
    }
    void next_line() {                          // the line shown is over
        bool ld = fb_r_ctrl >> 1 & 1;
        if (ld && !rep) rep = true;
        else if (lines == 0) vact = false;
        else { lines--; rep = false; la = (la + (fb_r_size & 0x3FF) + (fb_r_size >> 20 & 0x3FF)) & 0x1FFFFF; }
        k = 0;
    }
    // one pixel enable
    void tick() {
        unsigned hcount = spg_load & 0x3FF, vcount = spg_load >> 16 & 0x3FF;
        bool il = spg_ctrl >> 4 & 1;
        bool f_hmax = hc == hcount, f_half = hc == hcount >> 1, f_vmax = vc == vcount;
        bool vstep = f_hmax || (il && f_half), ev_field = vstep && f_vmax, field_nx = il && !field;
        bool hbl_n = hc == (spg_hblank & 0x3FF) ? true : hc == (spg_hblank >> 16 & 0x3FF) ? false : hbl;
        bool vbl_n = vc == (spg_vblank & 0x3FF) ? true : vc == (spg_vblank >> 16 & 0x3FF) ? false : vbl;
        // the picture's V-blank is the same for the whole line (docs/top-line.md): with interlace the state after the line's half-line step, taken at its first pixel
        unsigned vc_nx = f_vmax ? 0 : (vc + 1) & 0x3FF;
        bool vbl_m = !il ? vbl_n : vc_nx == (spg_vblank & 0x3FF) ? true : vc_nx == (spg_vblank >> 16 & 0x3FF) ? false : vbl_n;
        bool vbl_o = ls_q ? vbl_m : vbl_l;
        bool hs = hc <= (spg_width & 0x7F), vs = vc < (spg_width >> 8 & 0xF) * (il ? 2u : 1u);
        unsigned lcv = hbl_int & 0x3FF, mode = hbl_int >> 12 & 3; bool at_hbi = hc == (hbl_int >> 16 & 0x3FF);
        unsigned vin_c = il ? (vbl_int & 0x1FF) << 1 : vbl_int & 0x3FF, vout_c = il ? (vbl_int >> 16 & 0x1FF) << 1 : vbl_int >> 16 & 0x3FF;   // interlaced: the interrupt lines are field lines
        o_vin = vnew && vc == vin_c; o_vout = vnew && vc == vout_c;
        o_hbi = at_hbi && (mode == 2 || (mode == 0 && vc == lcv) || (mode == 1 && cnt <= 1));
        o_hs = pol ? !(hs ^ (vo_ctrl & 1)) : hs; o_vs = pol ? !(vs ^ (vo_ctrl >> 1 & 1)) : vs;
        // data enable: the picture's 640 columns from VO_STARTX (rtl gpu_fbread pic_de), outside the V-blank
        if (hc == startx) { pde = true; pdn = 639; } else if (pdn) pdn--; else pde = false;
        o_de = pde && !vbl_o; o_field = field; o_il = il;
        o_status = vs << 15 | hs << 14 | vbl_n << 13 | hbl_n << 12 | (hbl_n || vbl_n) << 11 | field << 10 | vc;
        // the picture
        bool pd = vo_ctrl >> 8 & 1, lev = f_hmax || ev_field;
        if (vact && hc == startx) lact = true;
        o_pic = lact;
        o_rgb = ((hbl_n || vbl_o) || (vo_ctrl >> 3 & 1)) ? 0 : lact ? pixel() : border;
        if (lact) {
            if (pd && !pdp) pdp = true;
            else { pdp = false; if (++k == npix()) { lact = false; ldone = true; next_line(); } }
        }
        if (lev) {
            unsigned sy = (ev_field ? field_nx : field) ? starty >> 16 & 0x3FF : starty & 0x3FF;
            bool match = (fb_r_ctrl & 1) && (ev_field ? sy == 1 : ((lc + 2) & 0x3FF) == sy);
            lact = false; pdp = false;
            if (vact && !ldone) next_line();
            ldone = false;
            if (ev_field) { vact = false; armed = false; }
            else if (armed) { vact = true; armed = false; }
            if (match) {
                bool fn = ev_field ? field_nx : field; unsigned fm = vo_ctrl >> 4 & 15;
                bool fsel = fm == 1 ? !fn : fm == 2 ? false : fm == 3 ? true : fn;
                armed = true; vact = false; la = (fsel ? sof2 : sof1) >> 2 & 0x1FFFFF; lines = fb_r_size >> 10 & 0x3FF;
                rep = false; k = 0;
            }
        }
        // the counters
        if (ev_field || (at_hbi && cnt <= 1)) cnt = lcv; else if (at_hbi) cnt = (cnt - 1) & 0x3FF;
        vnew = vstep;
        if (ev_field) { field = field_nx; lc = 0; } else if (f_hmax) lc = (lc + 1) & 0x3FF;
        if (vstep) vc = f_vmax ? 0 : (vc + 1) & 0x3FF;
        hc = f_hmax ? 0 : (hc + 1) & 0x3FF;
        hbl = hbl_n; vbl = vbl_n; vbl_l = vbl_o; ls_q = f_hmax;
    }
};
