// vmu_dec : the instruction decoder of the LC86: the opcode's class, operand form, length in bytes and cycles (docs/vmucore.md 2.1).
// sim/tb_dec.cpp compares it against the reference model's length_of / cycles_of for all 256 opcodes.
module vmu_dec (
    input  logic [7:0] op,
    output logic [5:0] cls,
    output logic [1:0] form,      // 0 none, 1 #imm, 2 direct d9, 3 indirect @Ri
    output logic [1:0] len,       // bytes - 1
    output logic [2:0] cyc        // cycles (1, 2, 4, 7)
);
  localparam [5:0] C_NOP=0, C_LD=1, C_ST=2, C_MOV=3, C_XCH=4, C_ALU=5, C_INC=6, C_DEC=7, C_SET1=8, C_CLR1=9, C_NOT1=10, C_BR=11, C_BZ=12, C_BNZ=13,
                   C_BRF=14, C_BE=15, C_BNE=16, C_BP=17, C_BN=18, C_BPC=19, C_DBNZ=20, C_PUSH=21, C_POP=22, C_CALL12=23, C_CALLF=24, C_CALLR=25,
                   C_JMP12=26, C_JMPF=27, C_RET=28, C_RETI=29, C_ROT=30, C_MUL=31, C_DIV=32, C_LDC=33, C_LDF=34, C_STF=35;
  always_comb begin
    cls = C_NOP; form = 2'd0; len = 2'd0; cyc = 3'd1;
    if ((op & 8'hE8) == 8'h08) begin cls = C_CALL12; len = 2'd1; cyc = 3'd2; end
    else if ((op & 8'hE8) == 8'h28) begin cls = C_JMP12; len = 2'd1; cyc = 3'd2; end
    else if (op >= 8'h40 && op[3]) begin                                       // bit instructions (0x48-0x4F, 0x58.. 0xF8-0xFF)
      form = 2'd2;
      case (op[7:5])
        3'b010: begin cls = C_BPC; len = 2'd2; cyc = 3'd2; end
        3'b011: begin cls = C_BP;  len = 2'd2; cyc = 3'd2; end
        3'b100: begin cls = C_BN;  len = 2'd2; cyc = 3'd2; end
        3'b101: begin cls = C_NOT1; len = 2'd1; end
        3'b110: begin cls = C_CLR1; len = 2'd1; end
        default: begin cls = C_SET1; len = 2'd1; end
      endcase
    end else begin
      case (op)
        8'h00: cls = C_NOP;
        8'h01: begin cls = C_BR; len = 2'd1; cyc = 3'd2; end
        8'h10: begin cls = C_CALLR; len = 2'd2; cyc = 3'd4; end
        8'h11: begin cls = C_BRF; len = 2'd2; cyc = 3'd4; end
        8'h20: begin cls = C_CALLF; len = 2'd2; cyc = 3'd2; end
        8'h21: begin cls = C_JMPF; len = 2'd2; cyc = 3'd2; end
        8'h22, 8'h23: begin cls = C_MOV; form = 2'd2; len = 2'd2; cyc = 3'd2; end
        8'h24, 8'h25, 8'h26, 8'h27: begin cls = C_MOV; form = 2'd3; len = 2'd1; end
        8'h30: begin cls = C_MUL; cyc = 3'd7; end
        8'h40: begin cls = C_DIV; cyc = 3'd7; end
        8'h31: begin cls = C_BE; form = 2'd1; len = 2'd2; cyc = 3'd2; end
        8'h32, 8'h33: begin cls = C_BE; form = 2'd2; len = 2'd2; cyc = 3'd2; end
        8'h34, 8'h35, 8'h36, 8'h37: begin cls = C_BE; form = 2'd3; len = 2'd2; cyc = 3'd2; end
        8'h41: begin cls = C_BNE; form = 2'd1; len = 2'd2; cyc = 3'd2; end
        8'h42, 8'h43: begin cls = C_BNE; form = 2'd2; len = 2'd2; cyc = 3'd2; end
        8'h44, 8'h45, 8'h46, 8'h47: begin cls = C_BNE; form = 2'd3; len = 2'd2; cyc = 3'd2; end
        8'h50: begin cls = C_LDF; cyc = 3'd2; end
        8'h51: begin cls = C_STF; cyc = 3'd2; end
        8'h52, 8'h53: begin cls = C_DBNZ; form = 2'd2; len = 2'd2; cyc = 3'd2; end
        8'h54, 8'h55, 8'h56, 8'h57: begin cls = C_DBNZ; form = 2'd3; len = 2'd1; cyc = 3'd2; end
        8'h60, 8'h61: begin cls = C_PUSH; form = 2'd2; len = 2'd1; cyc = 3'd2; end
        8'h70, 8'h71: begin cls = C_POP; form = 2'd2; len = 2'd1; cyc = 3'd2; end
        8'h80: begin cls = C_BZ; len = 2'd1; cyc = 3'd2; end
        8'h90: begin cls = C_BNZ; len = 2'd1; cyc = 3'd2; end
        8'hA0: begin cls = C_RET; cyc = 3'd2; end
        8'hB0: begin cls = C_RETI; cyc = 3'd2; end
        8'hC0, 8'hD0, 8'hE0, 8'hF0: cls = C_ROT;
        8'hC1: begin cls = C_LDC; cyc = 3'd2; end
        default: begin
          // the one-operand groups: low nibble 1 = #imm, 2/3 = d9, 4..7 = @Ri
          case (op[7:4])
            4'h0: cls = C_LD;
            4'h1: cls = C_ST;
            4'h6: cls = C_INC;
            4'h7: cls = C_DEC;
            4'hC: cls = C_XCH;
            default: cls = C_ALU;                     // 8 ADD 9 ADDC A SUB B SUBC D OR E AND F XOR
          endcase
          if (op[3:0] == 4'd1) begin form = 2'd1; len = 2'd1; end
          else if (op[3:2] == 2'b00) begin form = 2'd2; len = 2'd1; end
          else begin form = 2'd3; len = 2'd0; end
        end
      endcase
    end
  end
endmodule
