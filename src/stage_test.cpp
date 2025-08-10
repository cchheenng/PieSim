
/*
    This test is to test the stage module.
*/

#include "Stage.h"
#include <random>

SC_MODULE(Monitor) {
    sc_in_clk clk;
    sc_in<bool> reset;
    sc_in<bool> in_vld;
    sc_in<bool> in_rdy;
    sc_in<int> in_data;
    sc_in<bool> out_vld;
    sc_in<bool> out_rdy;
    sc_in<int> out_data;

    sc_port<sc_fifo_out_if<int>> fifo_data_in;  // Use out_if for writing
    sc_port<sc_fifo_out_if<int>> fifo_data_out; // Use out_if for writing

    SC_CTOR(Monitor) {
        SC_METHOD(monitor);
        sensitive << clk.pos();
        dont_initialize();
    };

    void monitor();
};

void Monitor::monitor() {

    if(reset.read()) {
        return;
    }

    if(in_vld.read() && in_rdy.read()) {
        fifo_data_in->write(in_data.read());
    }

    if(out_vld.read() && out_rdy.read()) {
        fifo_data_out->write(out_data.read());
    }

}


SC_MODULE(StageTest) {
    sc_in_clk clk;
    sc_out<bool> reset;
    sc_out<bool> in_vld;
    sc_in<bool> in_rdy;
    sc_out<int> in_data;
    sc_in<bool> out_vld;
    sc_out<bool> out_rdy;
    sc_in<int> out_data;

    // Add fifo channels as member variables
    sc_port<sc_fifo_in_if<int>> fifo_data_in;   // Use in_if for reading
    sc_port<sc_fifo_in_if<int>> fifo_data_out;  // Use in_if for reading

    SC_CTOR(StageTest) {
        SC_THREAD(testProcess);
    };

    void testProcess();
    
    private:
    void testReset();
    void testBasicWriteAndRead();
    void testPipeStall();
    void testRandom();


};

void StageTest::testProcess() {
    testReset();
    testBasicWriteAndRead();
    testPipeStall();
    testRandom();
    sc_stop();

}

void StageTest::testBasicWriteAndRead() {

    out_rdy.write(true);

    for(int i = 0; i < 3; i++) {
        in_vld.write(true);
        in_data.write(i);
        wait(10, SC_NS);
    }
    sc_assert(in_rdy.read() == true);
    in_vld.write(false);

    for(int i = 0; i < 3; i++) {
        sc_assert(out_vld.read() == true);
        sc_assert(out_data.read() == i);
        wait(10, SC_NS);
    }

    std::cout << sc_time_stamp() << " [STAGE TEST] Test Basic Write and Read Passed" << std::endl;

}


void StageTest::testReset() {
    reset.write(true);
    wait(10, SC_NS);
    reset.write(false);
    wait(10, SC_NS);

    // Check the output    
    sc_assert(out_data.read() == 0);
    sc_assert(out_vld.read() == false);
    sc_assert(in_rdy.read() == true);

    std::cout << sc_time_stamp() << " [STAGE TEST] Test Reset Passed" << std::endl;


}

void StageTest::testPipeStall() {

    out_rdy.write(false);
    wait(10, SC_NS);

    for(int i = 0; i < 3; i++) {
        in_vld.write(true);
        in_data.write(i);
        wait(10, SC_NS);
    }

    sc_assert(in_rdy.read() == false);

    for(int i = 0; i < 3; i++) {
        in_vld.write(true);
        in_data.write(i+3);
        wait(10, SC_NS);
    }

    out_rdy.write(true);
    in_vld.write(false);
    for(int i = 0; i < 3; i++) {
        sc_assert(out_vld.read() == true);
        sc_assert(out_data.read() == i);
        wait(10, SC_NS);
    }
    sc_assert(out_vld.read() == false);

    std::cout << sc_time_stamp() << " [STAGE TEST] Test Pipe Stall Passed" << std::endl;
}

void StageTest::testRandom() {

    std::mt19937 rng(420);

    for(int i = 0; i < 100; i++) {
        out_rdy.write(rng() % 2);
        in_vld.write(rng() % 2);

        int tmp_data = rng() % 100;
        in_data.write(tmp_data);
        wait(10, SC_NS);
    }

    in_vld.write(false);
    out_rdy.write(true);

    for(int i = 0; i < 4; i++) {
        wait(10, SC_NS);
    }

    for(int i = 0; i < 100; i++) {

        int in_data = fifo_data_in->num_available() ? fifo_data_in->read() : -1;
        int out_data = fifo_data_out->num_available() ? fifo_data_out->read() : -1;
        std::cout << sc_time_stamp() << " [STAGE TEST] in_data = " << in_data << " out_data = " << out_data << std::endl;

        sc_assert(in_data == out_data);

        wait(10, SC_NS);

    }

    std::cout << sc_time_stamp() << " [STAGE TEST] Test Random Passed" << std::endl;
}


int main(int argc, char *argv[]) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;
    sc_signal<bool> in_vld;
    sc_signal<int> in_data;
    sc_signal<bool> in_rdy;
    sc_signal<bool> out_vld;
    sc_signal<bool> out_rdy;
    sc_signal<int> out_data;
    
    // Create actual fifo objects instead of ports
    sc_fifo<int> fifo_in("fifo_in", 100);
    sc_fifo<int> fifo_out("fifo_out", 100);

    Stage<int> stage("stage", 3);
    stage.clk(clk);
    stage.reset(reset);
    stage.in_vld(in_vld);
    stage.in_data(in_data);
    stage.in_rdy(in_rdy);
    stage.out_vld(out_vld);
    stage.out_rdy(out_rdy);
    stage.out_data(out_data);

    Monitor monitor("monitor");
    monitor.clk(clk);
    monitor.reset(reset);
    monitor.in_vld(in_vld);
    monitor.in_rdy(in_rdy);
    monitor.in_data(in_data);   
    monitor.out_vld(out_vld);
    monitor.out_rdy(out_rdy);
    monitor.out_data(out_data);
    monitor.fifo_data_in(fifo_in);
    monitor.fifo_data_out(fifo_out);

    StageTest stageTest("stageTest");
    stageTest.clk(clk);
    stageTest.reset(reset);
    stageTest.in_vld(in_vld);
    stageTest.in_data(in_data);
    stageTest.in_rdy(in_rdy);
    stageTest.out_vld(out_vld);
    stageTest.out_rdy(out_rdy);
    stageTest.out_data(out_data);   
    stageTest.fifo_data_in(fifo_in);
    stageTest.fifo_data_out(fifo_out);

    sc_start();
    return 0;
}









