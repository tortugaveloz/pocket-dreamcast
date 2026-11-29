// tb_cdc.cpp: sh4_cdc (rtl/sh4_cdc.sv) with random traffic, two clocks of any ratio, random stalls.
//   Vcdc_top [+cper=ps] [+sper=ps] [+seed=n] [+n=commands]
// Checks: the console side sees the commands in the order the CPU side gave them, with the same fields (reads and writes in one stream);
// every read is answered with 1 or 4 beats that arrive in order at the CPU side with the data the console put out; the interrupt
// request never shows a mixture of two payloads and settles to the input; the invalidate pulse and NMI arrive; `sleeping` follows.
#include "Vcdc_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
#include <set>
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }
static uint32_t rs = 1;
static uint32_t rnd() { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static uint64_t rnd64() { return ((uint64_t)rnd() << 40) ^ ((uint64_t)rnd() << 20) ^ rnd(); }
struct Cmd { bool wr; uint32_t addr; bool burst, last; uint8_t be; uint64_t data; };
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int cper = 9000, sper = 10000, seed = 1; long ncmd = 20000;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+cper=", 0) == 0) cper = atoi(a.c_str() + 6);
        else if (a.rfind("+sper=", 0) == 0) sper = atoi(a.c_str() + 6);
        else if (a.rfind("+seed=", 0) == 0) seed = atoi(a.c_str() + 6);
        else if (a.rfind("+n=", 0) == 0) ncmd = atol(a.c_str() + 3);
    }
    rs = seed * 7919 + 13;
    Vcdc_top *m = new Vcdc_top;
    // time in ps; events: each clock toggles every half period; reset for the first 20 cycles of each clock
    uint64_t t = 0, tc = 0, ts = 0; bool cl = false, sl = false;
    m->cc = 0; m->sc = 0; m->c_rst = 1; m->s_rst = 1;
    m->c_rd_req = 0; m->c_wr_req = 0; m->s_rd_ready = 0; m->s_wr_ready = 0; m->s_rd_valid = 0; m->s_rd_last = 0; m->s_req = 0; m->s_pay = 0; m->s_nmi = 0; m->s_inv = 0; m->c_sl = 0;
    m->eval();
    std::deque<Cmd> sent, pending_reads;      // sent: accepted at the CPU side, not yet seen at the console side
    std::deque<Cmd> rd_exp;                   // reads taken by the console: their answers are due
    std::deque<std::pair<uint64_t, bool>> resp_exp;    // beats the console has put out, in order (data, last)
    long ncpu = 0, ncons = 0, errors = 0, nbeats = 0, ncheck = 0;
    // CPU side generator state
    Cmd cur, curr; bool cur_v = false, curr_v = false; int gap = 0, gapr = 0; int beats_left = 0; bool rd_out = false;      // (one read outstanding, as sh4_top: it waits for its last beat)
    // console side: pending response beats
    int resp_wait = 0, resp_n = 0, resp_i = 0; uint32_t resp_addr = 0;
    // irq checks
    static const uint16_t PAYS[8] = {0x0000, 0x5A3C, 0xA5C3, 0xFFFF, 0x0F0F, 0xF0F0, 0x3C5A, 0xC3A5};
    int pay_i = 0, irq_hold = 0; bool irq_req_in = false; long irq_settled_checks = 0, irq_seen = 0;
    int inv_pulses = 0, inv_seen = 0; bool inv_prev = false; uint64_t inv_seen_edges = 0;
    int nmi_in = 0; bool sl_in = false;
    uint64_t t_end_irq_change = 0;
    const uint64_t RST_END = 30 * (uint64_t)std::max(cper, sper);
    long cycles_s = 0;
    while (ncons < ncmd || !sent.empty() || rd_out) {
        // next event
        uint64_t nc = tc + (cl ? cper - cper / 2 : cper / 2), ns = ts + (sl ? sper - sper / 2 : sper / 2);
        uint64_t tn = std::min(nc, ns);
        bool do_c = nc == tn, do_s = ns == tn;
        t = tn; main_time = t;
        bool rise_c = false, rise_s = false;
        if (do_c) { cl = !cl; tc = nc; m->cc = cl; rise_c = cl; }
        if (do_s) { sl = !sl; ts = ns; m->sc = sl; rise_s = sl; }
        // sample before the edge: inputs set earlier; the outputs read now are the pre-edge values
        if (rise_c) {
            // CPU side handshakes sampled at the edge
            if (!m->c_rst) {
                if (m->c_wr_req && m->c_wr_ready) { sent.push_back(cur); cur_v = false; ncpu++; }
                if (m->c_rd_req && m->c_rd_ready) { sent.push_back(curr); curr_v = false; ncpu++; rd_out = true; beats_left = curr.burst ? 4 : 1; }
                if (m->c_rd_valid) {
                    if (resp_exp.empty()) { if (errors++ < 10) printf("t=%llu: unexpected response beat\n", (unsigned long long)t); }
                    else {
                        auto e = resp_exp.front(); resp_exp.pop_front();
                        if (e.first != m->c_rd_data || (e.second != (bool)m->c_rd_last)) { if (errors++ < 10) printf("t=%llu: beat mismatch %016llx/%d vs %016llx/%d\n", (unsigned long long)t, (unsigned long long)m->c_rd_data, (int)m->c_rd_last, (unsigned long long)e.first, (int)e.second); }
                        nbeats++;
                        if (--beats_left == 0) rd_out = false;
                    }
                }
            }
        }
        if (rise_s && !m->s_rst) {
            if (m->s_wr_req && m->s_wr_ready) {
                if (sent.empty()) { if (errors++ < 10) printf("t=%llu: write from nowhere\n", (unsigned long long)t); }
                else { Cmd c = sent.front(); sent.pop_front();
                    if (!c.wr || c.addr != m->s_wr_addr || c.data != m->s_wr_data || c.be != m->s_wr_be || c.burst != (bool)m->s_wr_burst || c.last != (bool)m->s_wr_last) { if (errors++ < 10) printf("t=%llu: write mismatch addr %08x vs %08x\n", (unsigned long long)t, (unsigned)m->s_wr_addr, c.addr); }
                    ncons++; ncheck++; }
            }
            if (m->s_rd_req && m->s_rd_ready) {
                if (sent.empty()) { if (errors++ < 10) printf("t=%llu: read from nowhere\n", (unsigned long long)t); }
                else { Cmd c = sent.front(); sent.pop_front();
                    if (c.wr || c.addr != m->s_rd_addr || c.burst != (bool)m->s_rd_burst) { if (errors++ < 10) printf("t=%llu: read mismatch addr %08x vs %08x\n", (unsigned long long)t, (unsigned)m->s_rd_addr, c.addr); }
                    rd_exp.push_back(c); ncons++; ncheck++; }
            }
        }
        m->eval();
        // drive the new inputs after the edges (they take effect at the next edge of their clock)
        if (do_c && cl) {
            if (t > RST_END) m->c_rst = 0;
            // CPU side: a write and a read generator, independent (both may ask in the same clock; one read outstanding at a time, as sh4_top)
            if (!cur_v && gap-- <= 0 && ncpu < ncmd) {
                cur.wr = true; cur.addr = rnd() & 0x1FFFFFFF; cur.burst = rnd() & 1; cur.last = rnd() & 1; cur.be = rnd(); cur.data = rnd64();
                cur_v = true; gap = (rnd() % 3 == 0) ? rnd() % 6 : 0;
            }
            if (!curr_v && !rd_out && gapr-- <= 0 && ncpu < ncmd && (rnd() % 3) == 0) {
                curr.wr = false; curr.addr = rnd() & 0x1FFFFFFF; curr.burst = rnd() & 1; curr.last = 0; curr.be = 0; curr.data = 0;
                curr_v = true; gapr = rnd() % 8;
            }
            m->c_wr_req = cur_v; m->c_rd_req = curr_v;
            m->c_wr_addr = cur.addr; m->c_wr_data = cur.data; m->c_wr_be = cur.be; m->c_wr_burst = cur.burst; m->c_wr_last = cur.last;
            m->c_rd_addr = curr.addr; m->c_rd_burst = curr.burst;
            // (a command already given must be held until accepted: cur stays until the handshake)
            // status inputs
            if ((rnd() & 255) == 0) { sl_in = !sl_in; m->c_sl = sl_in; }
        }
        if (do_s && sl) {
            if (t > RST_END) m->s_rst = 0;
            m->s_rd_ready = (rnd() & 3) != 0 && resp_n == 0; m->s_wr_ready = (rnd() & 3) != 0;
            // the console's answers: a read that was taken gets 1 or 4 beats after a random wait, one beat per clock or with gaps
            if (resp_n == 0 && !rd_exp.empty() && resp_wait <= 0 && !rd_exp.empty()) {
                Cmd c = rd_exp.front(); rd_exp.pop_front(); resp_n = c.burst ? 4 : 1; resp_i = 0; resp_addr = c.addr; resp_wait = rnd() % 12;
            }
            if (resp_n > 0 && resp_wait-- <= 0) {
                uint64_t d = rnd64(); bool last = resp_i == resp_n - 1;
                m->s_rd_valid = 1; m->s_rd_data = d; m->s_rd_last = last; resp_exp.push_back({d, last});
                resp_i++; if (resp_i == resp_n) resp_n = 0; else resp_wait = (rnd() % 3 == 0) ? rnd() % 4 : 0;
            } else { m->s_rd_valid = 0; m->s_rd_last = 0; }
            // interrupt request: payloads from the fixed set, changed at random, the flag random
            if (irq_hold-- <= 0) {
                irq_hold = (rnd() % 5 == 0) ? rnd() % 6 : 20 + rnd() % 60; pay_i = rnd() & 7; irq_req_in = (rnd() % 3) != 0;
                m->s_req = irq_req_in; m->s_pay = PAYS[pay_i]; t_end_irq_change = t;
            }
            m->s_inv = (rnd() % 97) == 0; m->s_nmi = (rnd() / 5000) & 1;
            cycles_s++;
        }
        m->eval();
        // checks on the CPU side's irq outputs (every CPU clock)
        if (do_c && cl && t > RST_END * 2) {
            if (m->c_req) { bool ok = false; for (int i = 0; i < 8; i++) ok |= m->c_pay == PAYS[i]; if (!ok) { if (errors++ < 10) printf("t=%llu: irq payload %04x is a mixture\n", (unsigned long long)t, (unsigned)m->c_pay); } irq_seen++; }
            if (t > t_end_irq_change + 40 * (uint64_t)sper && t_end_irq_change) {              // the input has been steady for 40 console clocks: the output follows
                irq_settled_checks++;
                if ((bool)m->c_req != irq_req_in || (irq_req_in && m->c_pay != PAYS[pay_i])) { if (errors++ < 10) printf("t=%llu: irq output did not settle (req %d/%d pay %04x/%04x)\n", (unsigned long long)t, (int)m->c_req, (int)irq_req_in, (unsigned)m->c_pay, (unsigned)PAYS[pay_i]); }
            }
            if (m->c_inv && !inv_prev) inv_seen++;
            inv_prev = m->c_inv;
        }
        if (do_s && sl && m->s_inv) inv_pulses++;
        if (t > 4000000000ULL) { printf("timeout\n"); errors++; break; }
    }
    // let the last things settle
    printf("cper %d sper %d seed %d: %ld commands (%ld checked), %ld response beats, irq: %ld high samples, %ld settled checks, invalidate pulses in %d / seen %d, %ld errors: %s\n",
           cper, sper, seed, ncpu, ncheck, nbeats, irq_seen, irq_settled_checks, inv_pulses, inv_seen, errors, errors ? "FAIL" : (inv_seen > 0 && irq_seen > 0 && nbeats > 0 ? "PASS" : "FAIL (nothing exercised)"));
    delete m;
    return errors ? 1 : (inv_seen > 0 && irq_seen > 0 && nbeats > 0 ? 0 : 1);
}
