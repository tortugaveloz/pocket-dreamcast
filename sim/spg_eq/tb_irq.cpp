// tb_irq.cpp (run_irq.sh): gpu_spg alone with XSH = 4, the console's 480i NTSC registers (SPG_LOAD 857 / 524, SPG_VBLANK 0x24 / 0x204, SPG_VBLANK_INT 0x104 / 0x15, KallistiOS's):
// the V-blank-in / out interrupts against the picture's own position (docs/sa2-tear.md). xs_on is 1 for the first `ext` frames of the CPU's count, then 0.
//   Vgpu_spg [ext=3] [mode=1 (480i) | 0 (240p: SPG_LOAD 857 / 261, SPG_VBLANK 0x18 / 0x104, VBLANK_INT 0x104 / 0x15)]
// Checks: from the field after the relock (ext + 2; the CPU count's first frame has the extra lines after a reset) every field of the picture has exactly one V-blank-in, at its line 260, and one V-blank-out at line 21; before it no field has more than two
// (the frame cut short by the relock gets its V-blank-in at the picture's end); no V-blank-in is lost: at least as many as the fields minus one.
#include "Vgpu_spg.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
int main(int argc, char **argv) {
    int ext = argc > 1 ? atoi(argv[1]) : 3, il = argc > 2 ? atoi(argv[2]) : 1;
    Vgpu_spg *m = new Vgpu_spg;
    auto tick = [&]() { m->clk = 0; m->eval(); m->clk = 1; m->eval(); };
    m->rst = 1; m->reg_we = 0; m->xs_on = 1; for (int i = 0; i < 4; i++) tick(); m->rst = 0;
    auto w = [&](int a, uint32_t v) { m->reg_we = 1; m->reg_addr = a; m->reg_wdata = v; tick(); m->reg_we = 0; tick(); tick(); tick(); };
    if (il) { w(0x036, 857 | 524 << 16); w(0x037, 0x204 | 0x24 << 16); w(0x033, 0x104 | 0x15 << 16); w(0x034, 0x10); }
    else    { w(0x036, 857 | 261 << 16); w(0x037, 0x104 | 0x18 << 16); w(0x033, 0x104 | 0x15 << 16); w(0x034, 0x00); }
    w(0x011, 1 << 23);                  // 27 MHz pixel clock
    // fields of the picture: ev_field; per field the V-blank-in / out interrupts counted and their line
    int fields = 0, nvin = 0, nvout = 0, bad = 0;
    int cur_in = 0, cur_out = 0, in_lc = -1, out_lc = -1;
    for (long c = 0; c < 120000000L && fields < 60; c++) {
        tick();
        if (m->ce) {
            if (m->ev_field) {
                if (fields > 0) printf("field %2d: V-blank-in x%d (line %d), out x%d (line %d)%s\n", fields, cur_in, in_lc, cur_out, out_lc, "");
                if (fields >= (ext < 1 ? 1 : ext) + 2) { if (cur_in != 1 || in_lc != 260 || cur_out != 1 || out_lc != 21) { bad++; } }
                else if (cur_in > 2 || cur_out > 1) bad++;
                nvin += cur_in; fields++; cur_in = cur_out = 0; in_lc = out_lc = -1;
            }
        }
        if (m->irq_vin) { cur_in++; in_lc = m->lc; }
        if (m->irq_vout) { cur_out++; out_lc = m->lc; }
        // the CPU's frame counter for xs_on: keep it on for `ext` of the picture's fields (the CPU frames are longer: count the picture's fields)
        m->xs_on = fields < ext;
    }
    if (nvin < fields - 1) bad++;
    printf("%d fields, %d V-blank-in, %d bad: %s\n", fields, nvin, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
