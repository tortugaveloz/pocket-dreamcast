// dc_bmux.sv : N masters (the CPU's reads of the boot ROM, the DMA engines, the loader) onto client B of dc_sdram. Each
// master has a read channel and a write channel in sh4_top's protocol and says which space it addresses (m_*_main: the
// main RAM, else the aux space). The lowest index goes first.
//   Reads   one at a time: the master is held from its request to the last beat of the data (the data goes back to it
//           alone); the next read is taken after that.
//   Writes  beat by beat (every beat has its own address), the lowest index first; no data comes back.
`default_nettype none
module dc_bmux #(parameter int N = 4) (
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
    logic              busy;                    // a read has been taken and its last beat is not back
    logic [N-1:0]      rid;                     // whose
    logic [N-1:0]      rsel;                    // the master asking (one hot, lowest first)
    always_comb begin
        rsel = '0;
        for (int i = N - 1; i >= 0; i--) if (m_rd_req[i]) begin rsel = '0; rsel[i] = 1'b1; end
    end
    always_comb begin
        b_rd_req = 1'b0; b_rd_main = 1'b0; b_rd_addr = '0; b_rd_burst = 1'b0;
        for (int i = 0; i < N; i++) if (rsel[i] && !busy) begin
            b_rd_req = 1'b1; b_rd_main = m_rd_main[i]; b_rd_addr = m_rd_addr[i*21 +: 21]; b_rd_burst = m_rd_burst[i];
        end
        m_rd_ready = busy ? '0 : (rsel & {N{b_rd_ready}});
        m_rd_valid = b_rd_valid ? rid : '0;
    end
    assign m_rd_data = b_rd_data;
    assign m_rd_last = b_rd_last;
    always_ff @(posedge clk) begin
        if (b_rd_req && b_rd_ready) begin busy <= 1'b1; rid <= rsel; end
        if (b_rd_valid && b_rd_last) busy <= 1'b0;
        if (rst) busy <= 1'b0;
    end
    // ---- writes
    logic [N-1:0] wsel;
    always_comb begin
        wsel = '0;
        for (int i = N - 1; i >= 0; i--) if (m_wr_req[i]) begin wsel = '0; wsel[i] = 1'b1; end
    end
    always_comb begin
        b_wr_req = |m_wr_req; b_wr_main = 1'b0; b_wr_addr = '0; b_wr_data = '0; b_wr_be = '0;
        for (int i = 0; i < N; i++) if (wsel[i]) begin
            b_wr_main = m_wr_main[i]; b_wr_addr = m_wr_addr[i*21 +: 21]; b_wr_data = m_wr_data[i*64 +: 64]; b_wr_be = m_wr_be[i*8 +: 8];
        end
        m_wr_ready = wsel & {N{b_wr_ready}};
    end
endmodule
`default_nettype wire
