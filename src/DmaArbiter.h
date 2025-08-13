/*
PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef __DMA_ARBITER_H__
#define __DMA_ARBITER_H__

#include <systemc>

template<int N>
SC_MODULE(DmaArbiter) {
    static_assert(N >= 1, "MASTER_NUM must be >= 1");

    // ports
    sc_in_clk         clk;
    sc_in<bool>         reset;          // 
    sc_in< sc_uint<N> > req;
    sc_in<bool>         ack;
    sc_out< sc_uint<N> > sel;           // one-hot

    // 公共方法用于访问内部信号（用于调试和跟踪）
    sc_uint<N> get_sel_shift() const { return sel_shift.read(); }
    bool get_wait_ack() const { return wait_ack.read(); }
    sc_uint<N> get_req_r() const { return req_r.read(); }
    sc_uint<N> get_last_grant() const { return last_grant.read(); }

    // regs -> sc_signal
    sc_signal< sc_uint<N> > sel_shift;  // 旋转 token
    sc_signal<bool>         wait_ack;   // 等待 ack
    sc_signal< sc_uint<N> > req_r;      // 请求快照（等待期间使用）
    sc_signal< sc_uint<N> > last_grant; // 上次授权的位

    SC_CTOR(DmaArbiter) {
        // 时序：合并三个 always@(posedge ...)
        SC_CTHREAD(seq, clk.pos());
        async_reset_signal_is(reset, /*active_high*/ true);

        // 组合：与 always @(*) 对齐
        SC_METHOD(comb);
        sensitive << req << req_r << wait_ack << sel_shift;
        dont_initialize();
        
        // 连接debug端口
        // debug_sel_shift.bind(sel_shift);
        // debug_wait_ack.bind(wait_ack);
        // debug_req_r.bind(req_r);
    }

private:
    // 左环移 1 位（N==1 时原样返回）
    static sc_uint<N> rol1(sc_uint<N> v) {
        if (N == 1) return v;
        return (sc_uint<N>)((v << 1) | (v >> (N - 1)));
    }

    // 时序逻辑：wait_ack / req_r / sel_shift
    void seq() {
        // async reset
        wait_ack = false;
        req_r    = 0;
        sel_shift = 1;   // 000...001
        last_grant = 0;  // 初始化为0
        wait();

        while (true) {
            const sc_uint<N> rq   = req.read();
            const bool any_req    = (rq != 0);
            const bool ack_v      = ack.read();
            const bool wait_ack_q = wait_ack.read();

            // 等价于：
            // if (!rst_n) wait_ack<=0;
            // else if (|req & ack) wait_ack<=0;
            // else if (|req) wait_ack<=1;
            bool wait_ack_d = wait_ack_q;
            if (any_req && ack_v)       wait_ack_d = false;
            else if (any_req)           wait_ack_d = true;
            // 若无请求则保持

            // 首次进入等待（|req && !wait_ack && !ack）时对 req 取快照
            if (any_req && !wait_ack_q && !ack_v) {
                req_r = rq;
            }

            // 当ack=1时更新last_grant并旋转token到下一个位置
            if (ack_v) {
                last_grant = sel.read();  // 记录当前授权的位
                sc_uint<N> s = sel_shift.read();
                if (s == 0) s = 1;      // 保险自恢复
                sel_shift = rol1(s);
            }

            wait_ack = wait_ack_d;
            wait();
        }
    }

    // 组合仲裁：从 last_grant 的下一个位置开始找第一个有请求的位
    void comb() {
        const sc_uint<N> mask = wait_ack.read() ? req_r.read() : req.read();

        // 从last_grant的下一个位置开始查找
        sc_uint<N> start_pos = last_grant.read();
        if (start_pos == 0) {
            start_pos = 1;  // 如果last_grant为0，从bit 0开始
        } else {
            start_pos = rol1(start_pos);  // 否则从下一个位置开始
        }
        
        sc_uint<N> out = start_pos;

        // 从start_pos开始，找到第一个有请求的位
        for (int i = 0; i < N; ++i) {
            if ((out & mask) != 0) {
                break;               // 命中，停在当前 out
            }
            out = rol1(out);         // 未命中则旋转到下一位
        }
        sel.write(out);
    }
};




#endif