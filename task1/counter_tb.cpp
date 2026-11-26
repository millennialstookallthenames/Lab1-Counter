
#include "Vcounter.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

int main(int argc, char **argv, char **env) {
    int i;
    int clk;
    int remaining = 0;
    bool pause = false;

    Verilated::commandArgs(argc, argv);
    // init top verilog instance
    Vcounter* top = new Vcounter;
    // init trace dump
    Verilated::traceEverOn(true);
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("counter.vcd");

    // initialize simulation inputs
    top->clk = 1;
    top->rst = 1;
    top->en = 0;

    // run simulation for many clock cycles
    for (i=0; i<300; i++) {

        // dump variables into VCD file and toggle clock
        for (clk=0; clk<2; clk++) {
            tfp->dump(2*i+clk);  // unit is ps!!!
            top->clk = !top->clk;
            top->eval();
        }

        if (remaining > 0){
            remaining --;
        }

        if (top->count != 0x9){
            pause = false;
        }

        if (top->count == 0x9 && !pause){
            pause = true;
            remaining = 3;
        }
        top->rst = (i < 2) || (i == 15) || (i == 6);
        top->en = (i > 4) && (remaining == 0);
        if (Verilated::gotFinish()) exit(0);
    }
    tfp->close();
    exit(0);
}
