// dc_wordval: the 2-bit value of an interact.json variable from the word the Pocket's bridge writes. The framework swaps the bytes of each word of the bridge when the core sets
// bridge_endian_little (core_top): a value 1 arrives as 0x01000000, and bits [1:0] are then always 0. The value is taken from [25:24] (the swapped case) or, when that is 0, from [1:0]
// (the case without the swap); a value of 0 is 0 either way.
module dc_wordval (
    input  wire [31:0] d,
    output wire [1:0]  v
);
    assign v = (|d[25:24]) ? d[25:24] : d[1:0];
endmodule
