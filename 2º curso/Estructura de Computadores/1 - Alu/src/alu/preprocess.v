module preprocess (
  output wire [3:0] AMod,
  output wire [3:0] BMod,
  input wire [3:0] A,
  input wire [3:0] B,
  input wire [2:0] Op
);

  wire add1, op1_A, op2_B, cpl;
  wire [3:0] Zero = 4'b0000;
  wire [3:0] One = 4'b0001;
  wire [3:0] Aux1;
  wire [3:0] Aux2; 

  assign add1 = Op[0];
  assign op1_A = Op[2] | ~Op[0] & Op[1];
  assign op2_B = Op[2] | ~Op[0] & Op[1];
  assign cpl = Op[0] & ~Op[1] & ~Op[2];

  mux2_1 mux1(Aux1, Zero, One, add1);
  mux2_1 mux2(AMod, Aux1, A, op1_A);
  mux2_1 mux3(Aux2, A, B, op2_B);
  compl1 compl1(BMod, Aux2, cpl);

endmodule