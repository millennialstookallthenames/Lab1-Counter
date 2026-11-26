
#include "Vcounter.h"
#include "verilated.h"
#include "verilated_vcd_c.h"
#include "Vbuddy.cpp"

int main(int argc, char **argv, char **env) {
    int i;
    int clk;
    int pauseCyclesRemaining = 0;
    bool wasAtNine = false;

    Verilated::commandArgs(argc, argv);
    // init top verilog instance
    Vcounter* top = new Vcounter;
    // init trace dump
    Verilated::traceEverOn(true);
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("counter.vcd");

    //initilaise vbuddy
    if (vbdOpen() != 1) return(-1);
    vbdHeader("Lab 1: Counter");

    // initialize simulation inputs
    top->clk = 1;
    top->rst = 1;
    top->en = 0;

    // run simulation for many clock cycles
    for (i=0; i<900; i++) {

        // dump variables into VCD file and toggle clock
        for (clk=0; clk<2; clk++) {
            tfp->dump(2*i+clk);  // unit is ps!!!
            // Hold the clock during the pause; en still selects direction.
            if (pauseCyclesRemaining == 0) {
                top->clk = !top->clk;
            }
            top->eval();
        }

        // for (int n = 1; n <= 4; n++){
        //     vbdHex(n, (int(top->count) >> (4*(n-1)) & 0xF));
        // }
        // vbdCycle(i+1);

        vbdPlot(int(top->count), 0, 255);

        top->rst = (i < 2) || (i == 15) || (i == 6);
        top->en = vbdFlag();

        if (top->rst) {
            pauseCyclesRemaining = 0;
            wasAtNine = false;
        } else {
            if (pauseCyclesRemaining > 0) {
                --pauseCyclesRemaining;
            }

            const bool atNine = top->count == 0x9;
            if (atNine && !wasAtNine) {
                pauseCyclesRemaining = 3;
            }
            wasAtNine = atNine;
        }

        if (Verilated::gotFinish()) exit(0);
    }

    vbdClose();
    tfp->close();
    exit(0);
}
