// vmu_fmt : a memory card that has no format mark (the root block's first word is not 0x55555555: no file yet, the Pocket filled the slot with 0xFF, or noise)
// gets the system blocks of an empty card, the same bytes as the Dreamcast core's card (tools/vmu_blank.py): the directory 241-253 zero, the FAT (254) with
// every block free but the directory chain and the two system blocks, the root block (255) with the mark, colours, date and layout.  The user blocks 0-199
// keep what they held (0xFF from the loader: erased flash).  Runs once after the slots are loaded; `busy` holds the CPU in reset until it is done.
//
// A game: when the instance JSON named a .vms (data slot 23) its bytes wait in the staging RAM (`gw` words, `sa` / `sd` the read port).  On a card with no format mark
// the game is installed as tools/vmu_mkcard.py does: its blocks 0..n-1 copied into the flash, directory entry 0 (type 0xCC, copy flag 0, first block 0, the 12-character name
// from the VMS header at 0x200 with every byte outside 0x20..0x7E turned into a space, the card's date, n blocks, header offset 1), FAT chain 0 -> 1 -> ... -> n-1 -> 0xFFFA.  A card
// that has the mark is never touched (the game is ignored).
module vmu_fmt (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        start,          // one clock: the card's image is in the flash
    output logic        busy,
    output logic        done,
    output logic        o_formatted,    // the sweep ran (for the bench)
    output logic        o_game,         // a game was installed (for the bench)
    output logic [14:0] ra,
    input  logic [31:0] rd,
    output logic        we,
    output logic [14:0] wa,
    output logic [31:0] wd,
    input  logic [14:0] gw,             // words of the staged .vms (0 = none); at most 16384
    output logic [13:0] sa,             // staging RAM read address (the data comes two clocks later)
    input  logic [31:0] sd
);
  logic [7:0] nblk;                      // blocks of the game
  logic       game;
  logic [31:0] nm0, nm1, nm2;            // the name, little-endian words
  function automatic [7:0] san(input [7:0] c);
    san = (c >= 8'h20 && c <= 8'h7E) ? c : 8'h20;
  endfunction
  function automatic [31:0] sanw(input [31:0] w);
    sanw = {san(w[31:24]), san(w[23:16]), san(w[15:8]), san(w[7:0])};
  endfunction
  function automatic [15:0] ent(input [8:0] i);
    if (game && i < {1'b0, nblk} - 9'd1) ent = {7'd0, i} + 16'd1;
    else if (game && i == {1'b0, nblk} - 9'd1) ent = 16'hFFFA;
    else if (i < 9'd241) ent = 16'hFFFC;
    else if (i == 9'd241) ent = 16'hFFFA;
    else if (i <= 9'd253) ent = {7'd0, i} - 16'd1;
    else ent = 16'hFFFA;
  endfunction
  function automatic [31:0] fw(input [14:0] w);
    logic [7:0] blk; logic [6:0] k;
    blk = w[14:7]; k = w[6:0];
    fw = 32'd0;
    if (blk == 8'd254) fw = {ent({1'b0, k, 1'b1}), ent({1'b0, k, 1'b0})};
    else if (blk == 8'd253 && game) begin
      case (k)
        7'd0: fw = 32'h000000CC;
        7'd1: fw = nm0;
        7'd2: fw = nm1;
        7'd3: fw = nm2;
        7'd4: fw = 32'h27119819;
        7'd5: fw = 32'h04590000;
        7'd6: fw = {8'h00, 8'h01, 8'h00, nblk};
        default: fw = 32'd0;
      endcase
    end
    else if (blk == 8'd255) begin
      case (k)
        7'd0, 7'd1, 7'd2, 7'd3: fw = 32'h55555555;
        7'd4:  fw = 32'hFFFFFF01;
        7'd5:  fw = 32'h00000064;
        7'd12: fw = 32'h27119819;
        7'd13: fw = 32'h04590000;
        7'd16: fw = 32'h000000FF;
        7'd17: fw = 32'h00FE00FF;
        7'd18: fw = 32'h00FD0001;
        7'd19: fw = 32'h0005000D;
        7'd20: fw = 32'h001F00C8;
        7'd21: fw = 32'h00800000;
        default: fw = 32'd0;
      endcase
    end
  endfunction
  typedef enum logic [3:0] {F_IDLE, F_RD0, F_RD1, F_RD2, F_NM, F_NM1, F_NM2, F_CP0, F_CP1, F_CP2, F_SWEEP, F_DONE} f_t;   // F_DONE is left to F_IDLE with one `done` pulse
  f_t st;
  logic [14:0] idx;
  logic [1:0]  nmi;
  assign busy = (st != F_IDLE) || start;
  always_ff @(posedge clk) begin
    we <= 1'b0; done <= 1'b0;
    if (!rst_n) begin st <= F_IDLE; o_formatted <= 1'b0; o_game <= 1'b0; ra <= 15'd0; game <= 1'b0; nblk <= 8'd0; end
    else case (st)
      F_IDLE: if (start) begin ra <= 15'd32640; st <= F_RD0; end            // block 255, word 0
      F_RD0: st <= F_RD1;
      F_RD1: st <= F_RD2;
      F_RD2: begin
        if (rd == 32'h55555555) st <= F_DONE;
        else begin
          o_formatted <= 1'b1;
          if (gw != 15'd0) begin
            game <= 1'b1; o_game <= 1'b1; nblk <= (gw + 15'd127) >> 7; nmi <= 2'd0;
            sa <= 14'd128; st <= F_NM;                                       // the name: words 128 .. 130 (the VMS header at 0x200)
          end else begin idx <= 15'd30848; st <= F_SWEEP; end                // block 241, word 0
        end
      end
      // the name: three words of the staging RAM (two clocks of latency each)
      F_NM: st <= F_NM1;
      F_NM1: st <= F_NM2;
      F_NM2: begin
        // (a file shorter than 0x20C bytes has no header: spaces)
        if (nmi == 2'd0) nm0 <= (gw > 15'd128) ? sanw(sd) : 32'h20202020;
        if (nmi == 2'd1) nm1 <= (gw > 15'd129) ? sanw(sd) : 32'h20202020;
        if (nmi == 2'd2) nm2 <= (gw > 15'd130) ? sanw(sd) : 32'h20202020;
        if (nmi == 2'd2) begin idx <= 15'd0; sa <= 14'd0; st <= F_CP0; end
        else begin nmi <= nmi + 2'd1; sa <= sa + 14'd1; st <= F_NM; end
      end
      // the copy: the game's blocks, a word at a time, staging RAM -> flash
      F_CP0: st <= F_CP1;
      F_CP1: st <= F_CP2;
      F_CP2: begin
        we <= 1'b1; wa <= idx; wd <= sd;
        if (idx == {nblk, 7'd0} - 15'd1) begin idx <= 15'd30848; st <= F_SWEEP; end
        else begin idx <= idx + 15'd1; sa <= idx[13:0] + 14'd1; st <= F_CP0; end
      end
      F_SWEEP: begin
        we <= 1'b1; wa <= idx; wd <= fw(idx);
        if (idx == 15'd32767) st <= F_DONE;
        else idx <= idx + 15'd1;
      end
      F_DONE: begin st <= F_IDLE; done <= 1'b1; end
      default: ;
    endcase
  end
endmodule
