// ck2.h: the testbench's clock edges.  Without CPU200BU one clock; with it clk2 (200 MHz, the CPU) runs two cycles per cycle of clk (100 MHz) with its rising edges together with
// clk's every second time: CLK_RISE is the edge where both rise, CLK_FALL gives the falling edge of clk and the mid rising edge of clk2.
#pragma once
#ifdef CPU200BU
#define CLK_FALL(m) do { (m)->clk2 = 0; (m)->eval(); (m)->clk = 0; (m)->clk2 = 1; (m)->eval(); (m)->clk2 = 0; (m)->eval(); } while (0)
#define CLK_RISE(m) do { (m)->clk = 1; (m)->clk2 = 1; (m)->eval(); } while (0)
#else
#define CLK_FALL(m) do { (m)->clk = 0; (m)->eval(); } while (0)
#define CLK_RISE(m) do { (m)->clk = 1; (m)->eval(); } while (0)
#endif
