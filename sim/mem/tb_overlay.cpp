// tb_overlay.cpp : dc_vfall's raster (858 x 525, 640 x 480 of DE) with dc_overlay's 64 squares: the squares of a known word at their
// places (8 x 8 pixels, 32 across, two rows, most significant bit first, white for a 1), and nothing else drawn.
#include "Vovl_top.h"
#include "verilated.h"
#include <cstdio>
#include <vector>
#include <cstdint>
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    Vovl_top *t = new Vovl_top;
    const uint64_t W = 0x8C0DB2A0A5A53C0Full, V = 0x0123456789ABCDEFull;
    t->data[6] = (uint32_t)(W >> 32); t->data[5] = (uint32_t)W; t->data[4] = 0x13579BDF; t->data[3] = 0xCAFEBABE; t->data[2] = 0x0F0F55AA; t->data[1] = 0x80000001; t->data[0] = 0x00FF00FF;   // (the top row, the middle, the bottom) t->rst = 1; t->clk = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    std::vector<uint32_t> pic(640 * 480, 0xFF00FF); long px = 0, frames = 0; bool pvs = false; long errors = 0;
    for (long c = 0; c < 9000000 && frames < 3; c++) {
        t->clk = 0; t->eval(); bool upd = t->ce; t->clk = 1; t->eval();       // (the overlay's registers take a new pixel at the edge where ce is high)
        if (t->o_vs && !pvs) { frames++; if (frames == 3) break; px = 0; }
        pvs = t->o_vs;
        if (upd && t->o_de && frames == 2 && px < 640 * 480) pic[px++] = t->o_rgb;
    }
    if (px != 640 * 480) { printf("%ld DE pixels in the picture, expected 307200\n", px); errors++; }
    else {
        for (int r = 0; r < 7; r++) for (int b = 0; b < 32; b++) {
            uint32_t word = r == 0 ? (uint32_t)(W >> 32) : r == 1 ? (uint32_t)W : r == 2 ? 0x13579BDFu : r == 3 ? 0xCAFEBABEu : r == 4 ? 0x0F0F55AAu : r == 5 ? 0x80000001u : 0x00FF00FFu;
            uint32_t want = (word >> (31 - b)) & 1 ? 0xF0F0F0 : 0x303030;
            uint32_t got = pic[(r * 8 + 4) * 640 + b * 8 + 4];
            if (got != want) { if (errors++ < 8) printf("square row %d col %d: %06x, expected %06x\n", r, b, got, want); }
        }
        if (pic[0] != 0x000000) { printf("the border: %06x\n", pic[0]); errors++; }
        if (pic[70 * 640 + 20] != 0x000000 || pic[100 * 640 + 300] != 0x000000) { printf("picture outside the squares is not black\n"); errors++; }
    }
    printf("%s\n", errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
