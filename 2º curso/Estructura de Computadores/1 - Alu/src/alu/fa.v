module fa (
  output wire c_out,
  output wire sum,
  input wire a, b, c_in
);

  assign {c_out, sum} = a + b + c_in;

endmodule