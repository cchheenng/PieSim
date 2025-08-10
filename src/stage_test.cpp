
/*
    This test is to test the stage module.
*/

#include "Stage.h"

SC_MODULE(StageTest) {
    sc_in_clk clk;
    sc_in<bool> reset;
    sc_in<bool> in_vld;
    sc_in<int> in_data;
    sc_out<bool> out_rdy;
    sc_out<int> out_data;

    SC_CTOR(StageTest) {
        SC_METHOD(testProcess);
        sensitive << clk.pos();
    }
    
    private:
    void testReset();


}

void StageTest::testReset() {
    reset.write(true);
    sc_start(10, SC_NS);
    reset.write(false);
    sc_start(10, SC_NS);

    // Check the output    
    sc_assert(out_data.read() == 0);
    sc_assert(out_vld.read() == false);
    sc_assert(in_rdy.read() == false);

    std::cout << "Test Reset Passed" << std::endl;

}




int main(int argc, char *argv[]) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;
    sc_signal<bool> in_vld;
    sc_signal<int> in_data;
    sc_signal<bool> out_rdy;
    sc_signal<int> out_data;

    Stage<int> stage("stage", 3);
    stage.clk(clk);
    stage.reset(reset);
    stage.in_vld(in_vld);
    stage.in_data(in_data);
    stage.out_rdy(out_rdy);
    stage.out_data(out_data);

    StageTest stageTest("stageTest");
    stageTest.clk(clk);
    stageTest.reset(reset);
    stageTest.in_vld(in_vld);
    stageTest.in_data(in_data);
    stageTest.out_rdy(out_rdy);
    stageTest.out_data(out_data);   

    sc_start();
    return 0;
}









