/*
   Reset-only testbench for Stage<T>
   - Test 1: Reset behavior
*/

#include <systemc.h>
#include "Stage.h"

static bool reset_test(
    sc_clock& clk,
    sc_signal<bool>& reset,
    sc_signal<bool>& in_vld,
    sc_signal<int>&  in_data,
    sc_signal<bool>& in_rdy,
    sc_signal<bool>& out_vld,
    sc_signal<int>&  out_data,
    sc_signal<bool>& out_rdy
) {
    const sc_time period = clk.period();

    // Init
    reset.write(true);
    in_vld.write(false);
    in_data.write(0);
    out_rdy.write(false);

    // Hold reset for a couple cycles
    sc_start(period);
    sc_start(period);

    // Release reset
    reset.write(false);

    // After deassert, in a few cycles: out_vld == 0, in_rdy == 1
    bool rdy_seen = false;
    for (int i = 0; i < 4; ++i) {
        sc_start(period);
        sc_assert(out_vld.read() == false);
        if (in_rdy.read()) { rdy_seen = true; break; }
    }
    sc_assert(rdy_seen);

    std::cout << "[RESET TEST] PASS" << std::endl;
    return true;
}

int sc_main(int, char*[]) {
    sc_clock clk("clk", sc_time(1, SC_NS));

    sc_signal<bool> reset;
    sc_signal<bool> in_vld;
    sc_signal<int> in_data;
    sc_signal<bool> in_rdy;
    sc_signal<bool> out_vld;
    sc_signal<int> out_data;
    sc_signal<bool> out_rdy;

    Stage<int> stage("stage", 3);
    stage.clk(clk);
    stage.reset(reset);
    stage.in_vld(in_vld);
    stage.in_data(in_data);
    stage.in_rdy(in_rdy);
    stage.out_vld(out_vld);
    stage.out_data(out_data);
    stage.out_rdy(out_rdy);

    // Run reset test
    (void)reset_test(clk, reset, in_vld, in_data, in_rdy, out_vld, out_data, out_rdy);

    return 0;
}


