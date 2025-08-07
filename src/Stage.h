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
    std::vector<bool> pipeline_valid;
    
    // Constructors
    Stage(sc_module_name);
    Stage(sc_module_name name, int depth);
    
    // Public methods
    void set_pipeline_depth(int depth);
    
    // Required for processes
    SC_HAS_PROCESS(Stage);
    
private:
    // Private methods
    void resize_pipeline(int depth);
    void combinational_logic();
    void sequential_logic();
};

// ============================================================================
// IMPLEMENTATION
// ============================================================================

// Default constructor implementation
template<typename T>
inline Stage<T>::Stage(sc_module_name) : pipeline_depth(1) {
    assert(pipeline_depth > 0 && "Pipeline depth must be greater than 0");
    
    SC_METHOD(combinational_logic);
    sensitive << in_vld << out_rdy << reset;
    
    SC_THREAD(sequential_logic);
    sensitive << clk.pos();
    
    // Initialize pipeline
    resize_pipeline(pipeline_depth);
}

// Constructor with depth parameter
template<typename T>
inline Stage<T>::Stage(sc_module_name name, int depth) : sc_module(name), pipeline_depth(depth) {
    assert(pipeline_depth > 0 && "Pipeline depth must be greater than 0");
    
    SC_METHOD(combinational_logic);
    sensitive << in_vld << out_rdy << reset;
    
    SC_THREAD(sequential_logic);
    sensitive << clk.pos();
    
    // Initialize pipeline
    resize_pipeline(pipeline_depth);
}

// Set pipeline depth
template<typename T>
inline void Stage<T>::set_pipeline_depth(int depth) {
    assert(depth > 0 && "Pipeline depth must be greater than 0");
    pipeline_depth = depth;
    resize_pipeline(pipeline_depth);
}

// Resize pipeline
template<typename T>
inline void Stage<T>::resize_pipeline(int depth) {
    pipeline_data.resize(depth);
    pipeline_valid.resize(depth, false);
    
    // Initialize all stages as invalid
    for(int i = 0; i < depth; i++) {
        pipeline_valid[i] = false;
    }
}



// Combinational logic - handles ready/valid signals
template<typename T>
inline void Stage<T>::combinational_logic() {
    if(reset.read()) {
        in_rdy.write(true);
        out_vld.write(false);
        return;
    }
    
    // Output valid when last stage has valid data
    bool last_stage_valid = pipeline_valid[pipeline_depth-1];
    out_vld.write(last_stage_valid);
    
    // Output data from last stage
    if(pipeline_valid[pipeline_depth-1]) {
        out_data.write(pipeline_data[pipeline_depth-1]);
    }
    
    // Input ready logic: can accept data if first stage is empty or pipeline can shift
    bool can_shift = true;
    
    // Check from back to front if we can shift
    for(int i = pipeline_depth-1; i >= 0; i--) {
        if(pipeline_valid[i]) {
            if(i == pipeline_depth-1) {
                // Last stage needs downstream ready to shift
                can_shift = out_rdy.read();
            } else {
                // Other stages need next stage empty to shift
                can_shift = !pipeline_valid[i+1];
            }
            if(!can_shift) break;
        }
    }
    
    bool first_stage_ready = !pipeline_valid[0] || can_shift;
    in_rdy.write(first_stage_ready);
}

// Sequential logic - handles data movement on clock edge
template<typename T>
inline void Stage<T>::sequential_logic() {
    while(true) {
        wait();
        
        if(reset.read()) {
            // Reset all pipeline stages
            for(int i = 0; i < pipeline_depth; i++) {
                pipeline_valid[i] = false;
            }
            continue;
        }
        
        // Handle pipeline movement from back to front
        // First check if we can shift the pipeline
        bool can_shift = true;
        if(pipeline_valid[pipeline_depth-1] && !out_rdy.read()) {
            can_shift = false;
        }
        
        if(can_shift) {
            // Shift data forward
            for(int i = pipeline_depth-1; i > 0; i--) {
                if(pipeline_valid[i-1]) {
                    pipeline_data[i] = pipeline_data[i-1];
                    pipeline_valid[i] = true;
                    pipeline_valid[i-1] = false;
                }
            }
            
            // Handle input stage
            if(in_vld.read() && in_rdy.read()) {
                pipeline_data[0] = in_data.read();
                pipeline_valid[0] = true;
            }
        }
    }
}

#endif