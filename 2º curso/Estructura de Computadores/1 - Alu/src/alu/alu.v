module alu (
  output wire [3:0] R,
  output wire zero,
  output wire carry,
  output wire sign,
  input wire [3:0] A,
  input wire [3:0] B,
  input wire c_in,
  input wire [2:0] Op
);

  wire [3:0] Op1;
  wire [3:0] Op2;
  wire [3:0] Sum;
  wire [3:0] Ul;

  preprocess preprocess(Op1, Op2, A, B, Op);
  sum4 sum4(Sum, carry, Op1, Op2, c_in);
  ul4 ul4(Ul, Op1, Op2, Op[1:0]);
  mux2_1 mux(R, Sum, Ul, Op[2]);
  assign sign = R[3];
  assign zero = (R == 4'b0000);

endmodule