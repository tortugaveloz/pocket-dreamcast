// gpu_yuv: the YUV converter (docs/gpu.md 5h). Macroblocks of YUV420 data written to the TA FIFO's YUV area become
// YUV422 texture data in video memory (the 64-bit view), where a texture of format 3 reads them: full-motion video.
//   A macroblock is 16 x 16 pixels in 384 bytes, 48 beats: U (8 x 8, a row a beat), V (8 x 8), then Y in four 8 x 8
//   blocks: top left, top right, bottom left, bottom right. A beat of Y is eight pixels of a row; with the four U and
//   the four V of the row's pair it makes sixteen bytes of texture, U Y V Y for every two pixels: two words written.
//   TA_YUV_TEX_BASE: where the texture starts. TA_YUV_TEX_CTRL: macroblocks a row - 1 (5:0), rows - 1 (13:8), and bit
//   16: one texture of all the macroblocks (0), or every macroblock a 16 x 16 texture of its own, one after the other
//   (1). Bit 24 (the input is YUV422) is not built. Writing either register starts over at the first macroblock; so
//   does the last macroblock (irq_done), and the count read at TA_YUV_TEX_CNT keeps its value until the next beat.
// The U and V rows wait in two small RAMs. A beat of Y stays on the port (the sender holds it) until its two words
// are written: nothing of it is kept here but the word being written. The writes are single beats on the tile
// accelerator's side of the write channel, when that one has nothing left (hold): the two never write together.
module gpu_yuv (
    input  logic        clk,
    input  logic        rst,
    input  logic        restart,                // TA_YUV_TEX_BASE or TA_YUV_TEX_CTRL was written
    input  logic [22:3] r_base,
    input  logic [5:0]  r_usz,                  // macroblocks a row - 1
    input  logic [5:0]  r_vsz,                  // rows of macroblocks - 1
    input  logic        r_tex,                  // every macroblock is a texture of its own
    input  logic        in_valid,               // a beat of the YUV area, held until it is taken
    output logic        in_ready,
    input  logic [63:0] in_data,
    input  logic        hold,                   // the tile accelerator is not idle
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic [63:0] vm_data,
    input  logic        vm_ready,
    output logic [12:0] count,                  // TA_YUV_TEX_CNT: macroblocks done
    output logic        irq_done
);
    typedef enum logic [2:0] { S_IDLE, S_W0, S_B0, S_B1, S_TAKE } st_t;
    st_t         st;
    logic [5:0]  bc;                            // the beat of the macroblock: 0-7 U, 8-15 V, 16-47 Y
    logic [5:0]  mx, my;
    logic        rs, fin;
    logic [22:3] wa, top_a, mb_a;               // the next word; the block pair's first row; the macroblock
    (* ramstyle = "M10K, no_rw_check" *) logic [63:0] um [8];
    (* ramstyle = "M10K, no_rw_check" *) logic [63:0] vm [8];
    logic [63:0] uq, vq;
    wire         is_y = bc[5] || bc[4];
    wire         half = bc[3];                  // the right-hand block of the pair
    wire         rowl = bc[2:0] == 3'd7;        // the block's last row
    wire         last = mx == r_usz && my == r_vsz;
    // the two words of a beat of Y: bytes U Y V Y of pixels 4k .. 4k + 3
    function automatic logic [63:0] word(input logic k);
        logic [15:0] u2, v2;
        logic [31:0] y4;
        u2 = uq[{half, k, 4'b0} +: 16]; v2 = vq[{half, k, 4'b0} +: 16]; y4 = in_data[{k, 5'b0} +: 32];
        return {y4[31:24], v2[15:8], y4[23:16], u2[15:8], y4[15:8], v2[7:0], y4[7:0], u2[7:0]};
    endfunction
    // one adder for the next word and the next row: a row is 4 * (n1 + 1) words on, less the two (or, at the top
    // right block's end, the four) already counted
    wire  [5:0]  n1   = r_tex ? 6'd0 : r_usz;
    wire  [22:3] wa_n = wa + (st == S_TAKE ? 20'({n1, !rowl, 1'b0}) : 20'd1);
    wire         go   = !rs && !restart;        // a beat right behind the register's write waits for the start
    assign in_ready = (st == S_IDLE && go && !is_y) || st == S_TAKE;
    assign vm_addr  = wa;
    always_ff @(posedge clk) begin
        logic [22:3] nxt;
        if (in_valid && in_ready && !is_y) begin
            if (!bc[3]) um[bc[2:0]] <= in_data;
            else        vm[bc[2:0]] <= in_data;
        end
        uq <= um[{bc[5], bc[2:1]}];             // the chroma row of the beat of Y that is waiting
        vq <= vm[{bc[5], bc[2:1]}];
        irq_done <= 1'b0;
        case (st)
            S_IDLE:
                if (rs) begin
                    rs <= 1'b0; fin <= 1'b0; bc <= '0; mx <= '0; my <= '0; count <= '0;
                    wa <= r_base; top_a <= r_base; mb_a <= r_base;
                end else if (in_valid && go) begin
                    if (!is_y) begin
                        bc <= bc + 1'b1;
                        if (fin) begin fin <= 1'b0; count <= '0; end
                    end else if (!hold) st <= S_W0;
                end
            S_W0: begin vm_data <= word(1'b0); vm_req <= 1'b1; st <= S_B0; end
            S_B0: if (vm_ready) begin vm_data <= word(1'b1); wa <= wa_n; st <= S_B1; end
            S_B1: if (vm_ready) begin vm_req <= 1'b0; wa <= wa_n; st <= S_TAKE; end
            S_TAKE: begin
                st <= S_IDLE; bc <= bc + 1'b1;
                if (!rowl) wa <= wa_n;
                else case ({bc[5], bc[3]})
                    2'b01: begin wa <= wa_n; top_a <= wa_n; end         // the bottom pair's first row
                    2'b11: begin                                        // the macroblock is done
                        nxt = last ? r_base : (r_tex || mx == r_usz) ? wa : mb_a + 20'd4;
                        wa <= nxt; top_a <= nxt; mb_a <= nxt;
                        bc <= '0; count <= count + 1'b1;
                        if (mx != r_usz) mx <= mx + 1'b1;
                        else begin mx <= '0; my <= my + 1'b1; end
                        if (last) begin my <= '0; fin <= 1'b1; irq_done <= 1'b1; end
                    end
                    default: wa <= top_a + 20'd2;                       // the right-hand block, from its first row
                endcase
            end
            default: st <= S_IDLE;
        endcase
        if (restart) rs <= 1'b1;
        if (rst) begin
            st <= S_IDLE; vm_req <= 1'b0; irq_done <= 1'b0; rs <= 1'b1;
        end
    end
endmodule

// gpu_yuv_stub: the converter's registers, counts and interrupt with nothing converted (docs/audio-cuts.md): the beats of the YUV area
// are taken (a frame's macroblocks counted, 48 beats each), TA_YUV_TEX_CNT and the end-of-frame interrupt behave as the converter's, and
// nothing is written to video memory. A game that waits for the converter's interrupt goes on; the movie's picture is not made.
module gpu_yuv_stub (
    input  logic        clk,
    input  logic        rst,
    input  logic        restart,
    input  logic [22:3] r_base,
    input  logic [5:0]  r_usz,
    input  logic [5:0]  r_vsz,
    input  logic        r_tex,
    input  logic        in_valid,
    output logic        in_ready,
    input  logic [63:0] in_data,
    input  logic        hold,
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic [63:0] vm_data,
    input  logic        vm_ready,
    output logic [12:0] count,
    output logic        irq_done
);
    logic [5:0] bc, mx, my;
    logic       rs, fin;
    wire        last = mx == r_usz && my == r_vsz;
    wire        go   = !rs && !restart;
    assign in_ready = go;
    assign vm_req = 1'b0;
    assign vm_addr = '0;
    assign vm_data = '0;
    always_ff @(posedge clk) begin
        irq_done <= 1'b0;
        if (rs) begin rs <= 1'b0; fin <= 1'b0; bc <= '0; mx <= '0; my <= '0; count <= '0; end
        else if (in_valid && go) begin
            if (fin) begin fin <= 1'b0; count <= '0; end
            if (bc == 6'd47) begin
                bc <= '0; count <= (fin ? 13'd0 : count) + 1'b1;
                if (mx != r_usz) mx <= mx + 1'b1;
                else begin mx <= '0; my <= my + 1'b1; end
                if (last) begin my <= '0; fin <= 1'b1; irq_done <= 1'b1; end
            end else bc <= bc + 1'b1;
        end
        if (restart) rs <= 1'b1;
        if (rst) begin rs <= 1'b1; irq_done <= 1'b0; end
    end
endmodule
