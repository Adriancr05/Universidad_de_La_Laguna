// Componentes varios

// Banco de registros de dos salidas y una entrada
module regfile (
  output wire [7:0] RD1,
  output wire [7:0] RD2,         //datos leidos
  input  wire       clk,         // Señal de reloj
  input  wire       we3,         //señal de habilitación de escritura
  input  wire [3:0] RA1,         //
  input  wire [3:0] RA2,         //direcciones de regs leidos y reg a escribir
  input  wire [3:0] WA3,         //
  input  wire [7:0] WD3          //dato a escribir
);

  reg [7:0] R[0:15];             //memoria de 32 registros de 8 bits de ancho

  initial
  begin
    $readmemb("regfile.dat",R);  // inicializa los registros a valores conocidos
  end  
  
  // El registro 0 siempre es cero
  // se leen dos reg combinacionalmente
  // y la escritura del tercero ocurre en flanco de subida del reloj
  always @(posedge clk)
  begin
    if (we3) R[WA3] <= WD3;	
  end
  
  assign RD1 = (RA1 != 0) ? R[RA1] : 0;
  assign RD2 = (RA2 != 0) ? R[RA2] : 0;

endmodule

// Sumador simple
module sum (
  output wire [9:0] Y,  // Salida del sumador
  input  wire [9:0] A,  // Operandos
  input  wire [9:0] B   // de la suma
); 

  assign Y = A + B;

endmodule

// Registro de tamaño configurable para modelar el PC. Cambia en cada flanco de subida de reloj o de reset
module registro #(parameter WIDTH = 8) (
  output reg  [WIDTH-1:0] Q,     // Salida del registro
  input  wire             clk,   //Señal de reloj
  input  wire             reset, // Señal de reseteo
  input  wire [WIDTH-1:0] D      // Entrada al registro
);

  always @(posedge clk, posedge reset)
  begin
    if (reset) Q <= 0;
    else       Q <= D;
  end

endmodule

// Multiplexor de dos entradas y una salida, de tamaño configurable. Si la señal de selección "s" vale 1, se pone el valor de d1 en la salida; d0 si vale 0
module mux2 #(parameter WIDTH = 8) (
  output wire [WIDTH-1:0] Y,   // Salida del multiplexor
  input  wire [WIDTH-1:0] D0,  // Entradas del
  input  wire [WIDTH-1:0] D1,  // multiplexor
  input  wire             s    // Selección
);

  assign Y = s ? D1 : D0;

endmodule

//Biestable para el flag de cero
//Biestable tipo D síncrono con reset asíncrono por flanco y entrada de habilitación de carga
module ffd (
  input wire clk,
  input wire reset,
  input wire d,
  input wire carga,
  output reg q
);

  always @(posedge clk, posedge reset)
  begin
    if (reset)
	    q <= 1'b0;
	  else
	    if (carga)
	      q <= d;
  end

endmodule 
