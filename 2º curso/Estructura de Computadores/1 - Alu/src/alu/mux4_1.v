module mux4_1 (
  output reg out,
  input wire a,
  input wire b,
  input wire c,
  input wire d,
  input wire [1:0] S
);

  always @(a, b, c, d, S)
  
  begin
    case (S)
      2'b00: begin
        out = a;
      end
      2'b01: begin
        out = b;
      end
      2'b10: begin
        out = c;
      end
      default: begin
        out = d;
      end
    endcase
  end

endmodule