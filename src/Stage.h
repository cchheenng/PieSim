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
#ifndef STAGE_DEBUG
#define STAGE_DEBUG 1
#endif

using namespace std;

template<typename T>
SC_MODULE(Stage) {
public:
    // Input interface
    sc_in_clk clk;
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
    void pipeProcess();
};

// ================== Template Implementations ==================

template<typename T>
Stage<T>::Stage(sc_module_name name, int depth)
    : sc_module(name), pipeline_depth(depth), pipeline_valid("pipeline_valid", depth) {
    assert(depth >= 1 && "pipeline depth must be >= 1");

    // Initialize pipeline data
    pipeline_data.assign(pipeline_depth, T());
    for (int i = 0; i < pipeline_depth; ++i) {
        pipeline_valid[i].write(false);
    }

    SC_METHOD(pipeProcess);
    sensitive << clk.pos();
    dont_initialize();

}

template<typename T>
void Stage<T>::pipeProcess() {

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

    if(in_vld.read() && in_rdy.read()) {
        std::cout << sc_time_stamp() << " in_data = " << in_data.read() << std::endl;
    }

    if(out_rdy.read() && out_vld.read()) {
        std::cout << sc_time_stamp() << " out_data = " << out_data.read() << std::endl;
    }

    // 1) Consume tail if ready
    std::vector<T> next_data = pipeline_data;
    std::vector<bool> next_valid(pipeline_depth, false);
    for (int i = 0; i < pipeline_depth; ++i) {
        next_valid[i] = pipeline_valid[i].read();
    }

    const bool consumer_ready = out_rdy.read();
    if (next_valid[pipeline_depth - 1] && consumer_ready) {
        next_valid[pipeline_depth - 1] = false;
    }

    // 2) Shift forward from tail to head
    for (int i = pipeline_depth - 1; i >= 1; --i) {
        if (!next_valid[i] && next_valid[i - 1]) {
            next_data[i] = next_data[i - 1];
            next_valid[i] = true;
            next_valid[i - 1] = false;
        }
    }

    // 3) Determine if we can accept input in THIS cycle
    if (in_vld.read() && in_rdy.read()) {
        next_data[0] = in_data.read();
        next_valid[0] = true;
    } 

    for (int i = 0; i < pipeline_depth; ++i) {
        pipeline_data[i] = next_data[i];
        pipeline_valid[i].write(next_valid[i]);
    }

    out_vld.write(next_valid[pipeline_depth - 1]);
    if (next_valid[pipeline_depth - 1]) {
        out_data.write(next_data[pipeline_depth - 1]);
    } else {
        out_data.write(T());
    }

    
    bool pipe_full = true;
    for (int i = 0; i < pipeline_depth; ++i) {
        pipe_full = pipe_full && next_valid[i];
    }
    const bool can_accept_next = !pipe_full || out_rdy.read();

    in_rdy.write(can_accept_next);

}



#endif