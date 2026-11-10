// tcache_sets.cpp : the texel cache's contract (rtl/gpu/tsp_tcache.sv), checked exhaustively without RTL: the four texels
// of a bilinear quad never need more than WAYS = 2 distinct 32-byte lines of one set. Every texture layout of
// front_model.h (twiddled at 16, 8 and 4 bits a texel and VQ index bytes, every size 1..1024 x 1..1024, at every byte
// offset of the base: the mip levels' offsets are not aligned; row-major 16-bit with the row length of the width or of
// TEXT_CONTROL's stride, from every address), every pair of neighbouring columns and rows including the wrap (clamped
// and mirrored quads use a subset of those lines).
//   tcache_sets [scheme]   0: set = line[5:0] (as built before the fix: fails, 1024-wide row-major textures whose base is
//                             not on a line boundary); 1 (default): set = line[5:0] ^ line[6]
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include "front_model.h"
static int scheme = 1;
static inline uint32_t setof(uint32_t a) { uint32_t l = a >> 5; return scheme ? ((l ^ ((l >> 6) & 1)) & 63) : (l & 63); }
// the worst number of distinct lines in one set among four addresses
static inline int worst(const uint32_t a[4]) {
    int w = 1;
    for (int i = 0; i < 4; i++) {
        int n = 1;
        for (int j = 0; j < i; j++) if ((a[j] >> 5) == (a[i] >> 5)) { n = 0; break; }
        if (!n) continue;
        for (int j = i + 1; j < 4; j++) if (setof(a[j]) == setof(a[i]) && (a[j] >> 5) != (a[i] >> 5)) {
            bool dup = false;
            for (int k = i + 1; k < j; k++) if ((a[k] >> 5) == (a[j] >> 5)) dup = true;
            if (!dup) n++;
        }
        if (n > w) w = n;
    }
    return w;
}
int main(int argc, char **argv) {
    if (argc > 1) scheme = atoi(argv[1]);
    long bad = 0; int wmax = 0;
    const uint32_t M = 1 << 23;
    // ---- twiddled: address = base + idx * 2, idx, idx / 2
    for (int lu = 0; lu <= 10; lu++) for (int lv = 0; lv <= 10; lv++) {
        int W = 1 << lu, H = 1 << lv;
        std::vector<uint32_t> tw((size_t)W * H);
        for (int v = 0; v < H; v++) for (int u = 0; u < W; u++) tw[(size_t)v * W + u] = fm::twid(u, v, W, H);
        for (int sc = 0; sc < 3; sc++) {
            long b0 = 0; int w0 = 0;
            #pragma omp parallel for reduction(+:b0) reduction(max:w0) schedule(dynamic, 16)
            for (int base = 0; base < 4096; base++) {
                for (int v = 0; v < H; v++) { int v1 = (v + 1) & (H - 1);
                    for (int u = 0; u < W; u++) { int u1 = (u + 1) & (W - 1);
                        uint32_t ix[4] = {tw[(size_t)v * W + u], tw[(size_t)v * W + u1], tw[(size_t)v1 * W + u], tw[(size_t)v1 * W + u1]}, a[4];
                        for (int k = 0; k < 4; k++) a[k] = (base + (sc == 0 ? ix[k] * 2 : sc == 1 ? ix[k] : ix[k] / 2)) & (M - 1);
                        int w = worst(a); if (w > w0) w0 = w; if (w > 2) b0++;
                    } }
            }
            if (b0) printf("twiddled %d x %d, %s: %ld quads need %d lines of a set\n", W, H, sc == 0 ? "16 bits" : sc == 1 ? "8 bits" : "4 bits", b0, w0);
            bad += b0; if (w0 > wmax) wmax = w0;
        }
    }
    // ---- row-major, 16 bits: a, a + du, a + dv, a + du + dv from any even address; rows of 2 W bytes or 64 * stride
    for (int lu = 0; lu <= 10; lu++) for (int lv = 0; lv <= 10; lv++) for (int st = 0; st <= 32; st++) {
        int W = 1 << lu, H = 1 << lv; long R = st == 0 ? 2 * W : 64 * st; long b0 = 0; int w0 = 0;
        long dus[2] = {2, -(2L * W - 2)}, dvs[2] = {R, -R * (H - 1)};
        for (uint32_t a0 = 0; a0 < 16384; a0 += 2) for (long du : dus) for (long dv : dvs) {
            uint32_t a[4] = {(uint32_t)(a0 + M) & (M - 1), (uint32_t)(a0 + du + 4 * M) & (M - 1), (uint32_t)(a0 + dv + 4 * M) & (M - 1), (uint32_t)(a0 + du + dv + 4 * M) & (M - 1)};
            int w = worst(a); if (w > w0) w0 = w; if (w > 2) b0++;
        }
        if (b0) printf("row-major %d x %d, %s %d: %ld quads need %d lines of a set\n", W, H, st ? "stride" : "rows of the width", st, b0, w0);
        bad += b0; if (w0 > wmax) wmax = w0;
    }
    printf("tcache_sets scheme %d: %s (at most %d lines of one set in a quad; %ld quads over two)\n", scheme, bad ? "FAIL" : "PASS", wmax, bad);
    return bad ? 1 : 0;
}
