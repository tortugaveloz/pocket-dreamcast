// dc_bmux.sv : N masters (the CPU's reads of the boot ROM, the DMA engines, the loader) onto client B of dc_sdram. Each
// master has a read channel and a write channel in sh4_top's protocol and says which space it addresses (m_*_main: the
// main RAM, else the aux space). The lowest index goes first.
//   Reads   one master at a time: it is held from its request to the last beat of the data (the data goes back to it
//           alone); the next read is taken after that (the DMA engines, master 4, may have two reads in flight).
//   Writes  beat by beat (every beat has its own address), the lowest index first; no data comes back.
`default_nettype none
module dc_bmux #(parameter int N = 4, parameter logic [N-1:0] DUP = '0) (       // DUP: the masters whose write data has the same word in both halves (the high half is then the low half's)
    input  wire              clk,
    input  wire              rst,
    input  wire  [N-1:0]     m_rd_req,
    input  wire  [N-1:0]     m_rd_main,
    input  wire  [N*21-1:0]  m_rd_addr,         // [23:3] of each
    input  wire  [N-1:0]     m_rd_burst,
    output logic [N-1:0]     m_rd_ready,
    output logic [N-1:0]     m_rd_valid,
    output logic [63:0]      m_rd_data,
    output logic             m_rd_last,
    input  wire  [N-1:0]     m_wr_req,
    input  wire  [N-1:0]     m_wr_main,
    input  wire  [N*21-1:0]  m_wr_addr,
    input  wire  [N*64-1:0]  m_wr_data,
    input  wire  [N*8-1:0]   m_wr_be,
    output logic [N-1:0]     m_wr_ready,
    // client B of dc_sdram
    output logic             b_rd_req,
    output logic             b_rd_main,
    output logic [23:3]      b_rd_addr,
    output logic             b_rd_burst,
    input  wire              b_rd_ready,
    input  wire              b_rd_valid,
    input  wire  [63:0]      b_rd_data,
    input  wire              b_rd_last,
    output logic             b_wr_req,
    output logic             b_wr_main,
    output logic [23:3]      b_wr_addr,
    output logic [63:0]      b_wr_data,
    output logic [7:0]       b_wr_be,
    input  wire              b_wr_ready
);
    // ---- reads
    // One master at a time owns the read channel from its first request to the last beat of its data; the data goes back to it alone. The DMA engines
    // (master 4, if there is one) may have a second read taken while the first one's data is still on its way back (the data returns in order and to
    // the same master): a unit of 32 bytes then takes 16 clocks of the memory and not 16 plus its latency. `ocnt` counts the reads in flight.
    logic [1:0]        ocnt;
    logic [N-1:0]      rid;                     // whose
    logic [N-1:0]      rsel;                    // the master asking (one hot, lowest first)
    always_comb begin
        rsel = '0;
        for (int i = N - 1; i >= 0; i--) if (m_rd_req[i]) begin rsel = '0; rsel[i] = 1'b1; end
    end
    wire               rd_acc = b_rd_req && b_rd_ready;
    wire               rd_dn  = b_rd_valid && b_rd_last;
    localparam int     PM = N > 4 ? 4 : 0;      // the master that may pipeline its reads
    wire               piped  = N > 4 && ocnt == 2'd1 && rid[PM] && rsel[PM] && !rd_dn;
    wire               can_rd = ocnt == 2'd0 || piped;
    always_comb begin
        b_rd_req = 1'b0; b_rd_main = 1'b0; b_rd_addr = '0; b_rd_burst = 1'b0;
        for (int i = 0; i < N; i++) if (rsel[i] && can_rd) begin
            b_rd_req = 1'b1; b_rd_main = m_rd_main[i]; b_rd_addr = m_rd_addr[i*21 +: 21]; b_rd_burst = m_rd_burst[i];
        end
        m_rd_ready = can_rd ? (rsel & {N{b_rd_ready}}) : '0;
        m_rd_valid = b_rd_valid ? rid : '0;
    end
    assign m_rd_data = b_rd_data;
    assign m_rd_last = b_rd_last;
    always_ff @(posedge clk) begin
        if (rd_acc) rid <= rsel;
        ocnt <= ocnt + {1'b0, rd_acc} - {1'b0, rd_dn};
        if (rst) ocnt <= 2'd0;
    end
    // ---- writes
    logic [N-1:0] wsel;
    logic [31:0]  w_hi;
    always_comb begin
        wsel = '0;
        for (int i = N - 1; i >= 0; i--) if (m_wr_req[i]) begin wsel = '0; wsel[i] = 1'b1; end
    end
    always_comb begin
        b_wr_req = |m_wr_req; b_wr_main = 1'b0; b_wr_addr = '0; b_wr_data = '0; b_wr_be = '0;
        w_hi = '0;
        for (int i = 0; i < N; i++) if (wsel[i]) begin
            b_wr_main = m_wr_main[i]; b_wr_addr = m_wr_addr[i*21 +: 21]; b_wr_data[31:0] = m_wr_data[i*64 +: 32]; b_wr_be = m_wr_be[i*8 +: 8];
            if (!DUP[i]) w_hi = m_wr_data[i*64 + 32 +: 32];
        end
        b_wr_data[63:32] = |(wsel & ~DUP) ? w_hi : b_wr_data[31:0];
        m_wr_ready = wsel & {N{b_wr_ready}};
    end
endmodule
`default_nettype wire
