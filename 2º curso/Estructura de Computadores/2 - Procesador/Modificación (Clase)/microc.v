//Microcontrolador sin memoria de datos de un solo ciclo
module microc (
  output wire [5:0] Opcode,
  output wire       z,
  input wire        clk,
  input wire        reset,
  input wire        s_abs,
  input wire        s_inc,
  input wire        s_inm,
  input wire        we3,
  input wire        wez,
  input wire [2:0]  Op
);

  wire [15:0] Instruction;
  wire [9:0] JumpDir, PCSum, NewPC, PC, One, S_inc_out;
  wire [7:0] RD1, RD2, WD3, AluOut, Inm;
  wire [3:0] RA1, RA2, WA3;
  wire zALU;

  assign One = 10'b0000000001;

  assign Opcode = Instruction [15:10];
  assign JumpDir = Instruction [9:0];
  assign RA1 = Instruction [11:8];
  assign RA2 = Instruction [7:4];
  assign WA3 = Instruction [3:0];
  assign Inm = Instruction [11:4];

  mux2 #(10) mux_abs(NewPC, PCSum, JumpDir, s_abs); 
  mux2 #(10) mux_inc(S_inc_out, JumpDir, One, s_inc);
  mux2 #(8) mux_inm(WD3, AluOut, Inm, s_inm);

  sum sum(PCSum, PC, S_inc_out);
  registro #(10) pc(PC, clk, reset,NewPC);
  memprog memprog(Instruction, clk, PC);
  regfile regfile(RD1, RD2, clk, we3, RA1, RA2, WA3, WD3);
  alu alu(AluOut, zALU, RD1, RD2, Op);
  ffd ffz(clk, reset, zALU, wez, z);

endmodule
