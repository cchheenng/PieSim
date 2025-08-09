/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef STAGE_H
#define STAGE_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <systemc.h>
#include <sysc/utils/sc_vector.h>
#include <queue>
#include <cassert>

using namespace std;

template<typename T>
SC_MODULE(Stage) {
public:
    // Input interface
    sc_in<bool> clk;
    sc_in<bool> reset;
    sc_in<bool> in_vld;
    sc_in<T> in_data;
    sc_out<bool> in_rdy;
    
    // Output interface  
    sc_out<bool> out_vld;
    sc_out<T> out_data;
    sc_in<bool> out_rdy;
    
    // Pipeline configuration
    int pipeline_depth;
    
    // Internal pipeline storage
    std::vector<T> pipeline_data;
    sc_core::sc_vector< sc_core::sc_signal<bool> > pipeline_valid;
    
    // Constructors
 
    Stage(sc_module_name name, int depth);
    
    // Required for processes
    SC_HAS_PROCESS(Stage);
    
private:
    // Private methods
    void sequential_logic();
    void comb_logic();
    

};


// ================== Template Implementations ==================

template<typename T>
    Stage<T>::Stage(sc_module_name name, int depth)
        : sc_module(name), pipeline_depth(0), pipeline_valid("pipeline_valid") {
    assert(depth >= 1 && "pipeline depth must be >= 1");

    // Fixed pipeline depth at elaboration for signals
    pipeline_depth = depth;
    pipeline_data.assign(pipeline_depth, T());
    pipeline_valid.init(pipeline_depth);
    for (int i = 0; i < pipeline_depth; ++i) {
        pipeline_valid[i].write(false);
    }

    SC_METHOD(sequential_logic);
    sensitive << clk.pos();
    dont_initialize();

    // Combinational readiness
    SC_METHOD(comb_logic);
    sensitive << reset << out_rdy;
    for (int i = 0; i < pipeline_depth; ++i) {
        sensitive << pipeline_valid[i];
    }
}

 

template<typename T>
void Stage<T>::sequential_logic() {
    // Synchronous process triggered on clk.pos()
    if (reset.read()) {
        // Synchronous reset
        out_vld.write(false);
        out_data.write(T());
        for (int i = 0; i < pipeline_depth; ++i) {
            pipeline_valid[i].write(false);
            pipeline_data[i] = T();
        }
        return;
    }

    // Drive outputs from current state (registered outputs)
    out_vld.write(pipeline_valid[pipeline_depth - 1].read());
    if (pipeline_valid[pipeline_depth - 1].read()) {
        out_data.write(pipeline_data[pipeline_depth - 1]);
    } else {
        out_data.write(T());
    }

    // Compute next state
    std::vector<T> next_data = pipeline_data;
    std::vector<bool> next_valid(pipeline_depth, false);
    for (int i = 0; i < pipeline_depth; ++i) {
        next_valid[i] = pipeline_valid[i].read();
    }

    const bool consumer_ready = out_rdy.read();

    // 1) Consume tail if ready
    if (next_valid[pipeline_depth - 1] && consumer_ready) {
        next_valid[pipeline_depth - 1] = false;
    }

    // 2) Shift forward from tail to head using next_valid for cascading moves
    for (int i = pipeline_depth - 1; i >= 1; --i) {
        const bool next_stage_empty = !next_valid[i];
        if (pipeline_valid[i - 1].read() && next_stage_empty) {
            next_data[i] = pipeline_data[i - 1];
            next_valid[i] = true;
            next_valid[i - 1] = false;
        }
    }

    // 3) Determine if we can accept input in THIS cycle (before writing new input)
    const bool can_accept_now = !next_valid[0];

    // 4) Capture new input if handshake (this cycle)
    if (in_vld.read() && can_accept_now) {
        next_data[0] = in_data.read();
        next_valid[0] = true;
    }

    // 5) Commit next state
    pipeline_data.swap(next_data);
    for (int i = 0; i < pipeline_depth; ++i) {
        pipeline_valid[i].write(next_valid[i]);
    }
}

template<typename T>
void Stage<T>::comb_logic() {
    // Combinational in_rdy based on current occupancy and downstream readiness
    if (reset.read()) {
        in_rdy.write(false);
        return;
    }

    // Snapshot current valid bits
    std::vector<bool> curr_valid(pipeline_depth, false);
    for (int i = 0; i < pipeline_depth; ++i) {
        curr_valid[i] = pipeline_valid[i].read();
    }

    // Predict this-cycle shifts due to consumer readiness
    // Note: This is a look-ahead within the same cycle to reflect can_accept_now
    if (curr_valid[pipeline_depth - 1] && out_rdy.read()) {
        curr_valid[pipeline_depth - 1] = false;
    }
    for (int i = pipeline_depth - 1; i >= 1; --i) {
        const bool next_stage_empty = !curr_valid[i];
        if (pipeline_valid[i - 1].read() && next_stage_empty) {
            curr_valid[i] = true;
            curr_valid[i - 1] = false;
        }
    }

    const bool can_accept_now = !curr_valid[0];
    in_rdy.write(can_accept_now);
}

#endif