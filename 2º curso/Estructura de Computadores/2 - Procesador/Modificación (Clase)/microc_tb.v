`timescale 1 ns / 10 ps
module microc_tb;

  // declaración de variables
  wire [5:0] Opcode;
  wire z;
  reg clk, reset, s_abs, s_inc, s_inm, we3, wez;
  reg [2:0] Op;

  // instanciación del camino de datos
  microc microc(Opcode, z, clk, reset, s_abs, s_inc, s_inm, we3, wez, Op);

  // generación de reloj clk
  always
  begin
    clk = 1'b1;
    #10;
    clk = 1'b0;
    #10;
  end

  // Reseteo y configuración de salidas del testbench
  initial
  begin
    $dumpfile("microc_tb.vcd");
    $dumpvars;
    $dumpvars(0,microc.regfile.R[0]);
    $dumpvars(0,microc.regfile.R[1]);
    $dumpvars(0,microc.regfile.R[2]);
    $dumpvars(0,microc.regfile.R[3]);
    $dumpvars(0,microc.regfile.R[4]);
    $dumpvars(0,microc.regfile.R[5]);
    $dumpvars(0,microc.regfile.R[6]);
    $dumpvars(0,microc.regfile.R[7]);
    $dumpvars(0,microc.regfile.R[8]);
    $dumpvars(0,microc.regfile.R[9]);
    // señal de reset
    reset = 1'b1;
    #5;
    reset = 1'b0;
  end

  // Bloque simulación señales control por ciclo
  initial
  begin
    #10
    // ciclo 1: 0x0000     j Start
    s_abs = 1'b1;
    s_inc = 1'b0;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 2: 0x0003     start: li #5 R7
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b1;
    we3 = 1'b1;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 3: 0x0004     li #3 R7
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b1;
    we3 = 1'b1;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 4: 0x0005     and R7 R5 R9
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b100;
    #20
    // ciclo 5: 0x0006     bucle: sub R5 R9 R9
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b011;
    #20
    // ciclo 6: 0x0007     jrz fin
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 7: 0x0008     add R7 R9 R7
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b010;
    #20
    // ciclo 8: 0x0009     jr bucle
    s_abs = 1'b0;
    s_inc = 1'b0;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 9: 0x0006     bucle: sub R5 R9 R9
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b011;
    #20
    // ciclo 10: 0x0007    jrz fin
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 11: 0x0008    add R7 R9 R7
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b010;
    #20
    // ciclo 12: 0x0009    jr bucle
    s_abs = 1'b0;
    s_inc = 1'b0;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 13: 0x0006    bucle: sub R5 R9 R9
    s_abs = 1'b0;
    s_inc = 1'b1;
    s_inm = 1'b0;
    we3 = 1'b1;
    wez = 1'b1;
    Op = 3'b011;
    #20
    // ciclo 14: 0x0007    jrz fin
    s_abs = 1'b0;
    s_inc = 1'b0;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    // ciclo 15: 0x000A    fin: jr fin
    s_abs = 1'b0;
    s_inc = 1'b0;
    s_inm = 1'b0;
    we3 = 1'b0;
    wez = 1'b0;
    Op = 3'b000;
    #20
    $finish;
  end

endmodule
