/*
    Stage Template Test - A test for the pipeline stage template
*/

#include "Stage.h"
#include <systemc.h>

// Test data type
struct TestData {
    int value;
    int id;
    
    TestData() : value(0), id(0) {}
    TestData(int v, int i) : value(v), id(i) {}
    
    bool operator==(const TestData& other) const {
        return value == other.value && id == other.id;
    }
    
    friend ostream& operator<<(ostream& os, const TestData& data) {
        os << "TestData(value=" << data.value << ", id=" << data.id << ")";
        return os;
    }
    
    // Support for sc_trace
    friend void sc_trace(sc_trace_file* tf, const TestData& d, const string& name) {
        sc_trace(tf, d.value, name + ".value");
        sc_trace(tf, d.id, name + ".id");
    }
};

// Test stimulus module
SC_MODULE(TestStimulus) {
    sc_in<bool> clk;
    sc_out<bool> reset;
    sc_out<bool> in_vld;
    sc_out<TestData> in_data;
    sc_in<bool> in_rdy;
    
    sc_out<bool> out_rdy;
    sc_in<bool> out_vld;
    sc_in<TestData> out_data;
    
    SC_CTOR(TestStimulus) {
        SC_THREAD(stimulus);
        SC_THREAD(monitor);
    }
    
    void stimulus() {
        // Reset sequence
        reset.write(true);
        in_vld.write(false);
        out_rdy.write(true);
        wait(20, SC_NS);
        reset.write(false);
        wait(10, SC_NS);
        
        cout << "\n=== Test 1: Basic data flow ===" << endl;
        // Send some data
        for(int i = 1; i <= 5; i++) {
            wait(clk.posedge_event());
            in_vld.write(true);
            in_data.write(TestData(i * 10, i));
            cout << "@ " << sc_time_stamp() << " - Sending: " << TestData(i * 10, i) << endl;
            
            // Wait for ready
            wait(1, SC_NS);
            if(!in_rdy.read()) {
                cout << "Waiting for input ready..." << endl;
                do {
                    wait(clk.posedge_event());
                    wait(1, SC_NS);
                } while(!in_rdy.read());
            }
        }
        
        in_vld.write(false);
        wait(50, SC_NS);
        
        cout << "\n=== Test 2: Backpressure test ===" << endl;
        // Test backpressure by disabling output ready
        out_rdy.write(false);
        wait(10, SC_NS);
        
        // Send data that should cause backpressure
        for(int i = 6; i <= 10; i++) {
            wait(clk.posedge_event());
            in_vld.write(true);
            in_data.write(TestData(i * 10, i));
            cout << "@ " << sc_time_stamp() << " - Sending (backpressure): " << TestData(i * 10, i) << endl;
            
            wait(1, SC_NS);
            if(!in_rdy.read()) {
                cout << "Backpressure detected - input not ready" << endl;
                break;
            }
        }
        
        in_vld.write(false);
        wait(30, SC_NS);
        
        // Re-enable output ready
        cout << "Re-enabling output ready..." << endl;
        out_rdy.write(true);
        wait(50, SC_NS);
        
        cout << "\nTest completed!" << endl;
        sc_stop();
    }
    
    void monitor() {
        while(true) {
            wait(clk.posedge_event());
            wait(1, SC_NS);
            
            if(out_vld.read() && out_rdy.read()) {
                cout << "@ " << sc_time_stamp() << " - Received: " << out_data.read() << endl;
            }
        }
    }
};

int sc_main(int argc, char* argv[]) {
    // Signals
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;
    sc_signal<bool> in_vld;
    sc_signal<TestData> in_data;
    sc_signal<bool> in_rdy;
    sc_signal<bool> out_vld;
    sc_signal<TestData> out_data;
    sc_signal<bool> out_rdy;
    
    // Create stage with depth 3
    Stage<TestData> stage("stage", 3);
    stage.clk(clk);
    stage.reset(reset);
    stage.in_vld(in_vld);
    stage.in_data(in_data);
    stage.in_rdy(in_rdy);
    stage.out_vld(out_vld);
    stage.out_data(out_data);
    stage.out_rdy(out_rdy);
    
    // Create test stimulus
    TestStimulus stimulus("stimulus");
    stimulus.clk(clk);
    stimulus.reset(reset);
    stimulus.in_vld(in_vld);
    stimulus.in_data(in_data);
    stimulus.in_rdy(in_rdy);
    stimulus.out_vld(out_vld);
    stimulus.out_data(out_data);
    stimulus.out_rdy(out_rdy);
    
    cout << "Starting Stage Template Test..." << endl;
    cout << "Pipeline depth: " << stage.pipeline_depth << endl;
    
    // Run simulation
    sc_start();
    
    return 0;
}
