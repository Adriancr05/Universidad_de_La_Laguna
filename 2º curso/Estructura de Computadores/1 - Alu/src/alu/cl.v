module cl (
  output wire out,
  input wire a,
  input wire b,
  input wire [1:0] S
);

  wire and_wire, or_wire, xor_wire, not_wire;

  and and1(and_wire, a, b);
  or or1(or_wire, a, b);
  xor xor1(xor_wire, a, b);
  not not1(not_wire, a);

  mux4_1 mux(out, and_wire, or_wire, xor_wire, not_wire, S);

endmodule