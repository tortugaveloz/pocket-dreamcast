// the byte-swapped and the plain word of an interact.json value (dc_wordval): 0x01000000 and 0x00000001 are 1, 0x02000000 and 2 are 2, 0x03000000 and 3 are 3, 0 is 0
module tb_wordval;
    logic [31:0] d; wire [1:0] v; int err = 0;
    dc_wordval u (.d, .v);
    task chk(input [31:0] w, input [1:0] e);
        d = w; #1; if (v !== e) begin $display("FAIL word %08x: got %0d expected %0d", w, v, e); err++; end
    endtask
    initial begin
        chk(32'h00000000, 0); chk(32'h00000001, 1); chk(32'h00000002, 2); chk(32'h00000003, 3);
        chk(32'h01000000, 1); chk(32'h02000000, 2); chk(32'h03000000, 3);
        if (err == 0) $display("wordval PASS"); else $display("wordval FAIL %0d", err);
        $finish;
    end
endmodule
