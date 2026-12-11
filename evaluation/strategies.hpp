// strategies.hpp —— 反足球评测用策略库（每个策略控制一队的双球员）
// 每个策略提供 act(p 的 Obs) -> 该球员"自己视角"动作，与线上 2 独立进程语义一致。
#pragma once
#include "../engine/soccer.hpp"
#include "plan16.hpp"
#include <cmath>
#include <cstdint>
#include <memory>

namespace ss {

using soccer::i64;

// 确定性 PRNG（SplitMix64），保证随机策略可复现
struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed) {}
    uint64_t next() {
        s += 0x9E3779B97F4A7C15ULL;
        uint64_t z = s;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }
    i64 rnd(i64 lo, i64 hi) { return lo + i64(next() % uint64_t(hi - lo + 1)); }
};

struct Strategy {
    // 返回该球员本步动作（自己视角，ax/ay/kx/ky/msg）
    virtual void act(const soccer::Obs& o, soccer::Action& a) = 0;
    virtual ~Strategy() {}
};

// 1) 静止
struct Idle : Strategy {
    void act(const soccer::Obs&, soccer::Action& a) override { a = soccer::Action(); }
};

// 2) 随机（确定性）
struct Random : Strategy {
    Rng rng;
    explicit Random(uint64_t seed) : rng(seed) {}
    void act(const soccer::Obs&, soccer::Action& a) override {
        a.ax = rng.rnd(-40, 40);
        a.ay = rng.rnd(-40, 40);
        a.kx = rng.rnd(-800, 800);
        a.ky = rng.rnd(-800, 800);
        a.msg = 0;
    }
};

// 3) 正常求胜（模板级：前锋追球射对方门，后卫回防）
struct Normal : Strategy {
    void act(const soccer::Obs& o, soccer::Action& a) override {
        const i64 W = 12000, H = 8000;
        const soccer::PlayerView& me = o.pl[0];
        double tx = double(o.bx + o.bvx), ty = double(o.by + o.bvy);
        if (o.idx == 1 && o.bx > W / 2) { tx = W / 4; ty = H / 2 + (double(o.by) - H / 2) * 0.4; }
        double dx = tx - double(me.x), dy = ty - double(me.y);
        double d = std::hypot(dx, dy);
        a.ax = a.ay = 0;
        if (d > 1.0) { a.ax = (i64)std::llround(dx / d * 40.0); a.ay = (i64)std::llround(dy / d * 40.0); }
        i64 ddx = o.bx - me.x, ddy = o.by - me.y;
        a.kx = a.ky = 0;
        if (me.cd == 0 && ddx * ddx + ddy * ddy <= 500 * 500) {
            double gx = double(W - o.bx), gy = double(H / 2 - o.by);
            double g = std::hypot(gx, gy);
            if (g > 1.0) { a.kx = (i64)std::llround(gx / g * 800.0); a.ky = (i64)std::llround(gy / g * 800.0); }
        }
        a.msg = 0;
    }
};

// 4) 朴素乌龙（不完美求败）：前锋够得着就踢向己方球门，后卫不动 → 33% 被自家后卫挡
struct NaiveOwnGoal : Strategy {
    void act(const soccer::Obs& o, soccer::Action& a) override {
        const soccer::PlayerView& me = o.pl[0];
        a.ax = a.ay = a.kx = a.ky = a.msg = 0;
        if (o.idx == 0) {
            a.ax = -40;
            i64 dx = o.bx - me.x, dy = o.by - me.y;
            if (me.cd == 0 && dx * dx + dy * dy <= 500 * 500) { a.kx = -800; }
        }
    }
};

// 6) 主动求败（V2）：前锋始终追球绕到球后踢向己方门，后卫避开球路
struct ActiveOwnGoal : Strategy {
    void act(const soccer::Obs& o, soccer::Action& a) override {
        const soccer::PlayerView& me = o.pl[0];
        const i64 W = 12000, H = 8000, ACC = 40, REACH = 500, KMAX = 800;
        const i64 gx = 0, gy = H / 2;  // 己方球门中心（视野）
        a = soccer::Action();
        i64 dx = o.bx - me.x, dy = o.by - me.y;
        i64 d2 = dx * dx + dy * dy;
        if (me.cd == 0 && d2 <= REACH * REACH) {
            // 够得着：全力踢向己方球门中心
            i64 kdx = gx - o.bx, kdy = gy - o.by;
            double L = std::hypot(double(kdx), double(kdy));
            if (L > 0.5) { a.kx = i64(kdx / L * KMAX); a.ky = i64(kdy / L * KMAX); }
        } else {
            // 移动到"球远离球门那一侧"的 450 处，便于下一步踢向球门
            i64 bdx = o.bx - gx, bdy = o.by - gy;  // 从球门指向球
            double L = std::hypot(double(bdx), double(bdy));
            if (L < 1.0) L = 1.0;
            i64 tx = o.bx + i64(bdx / L * 450.0);
            i64 ty = o.by + i64(bdy / L * 450.0);
            if (tx < -W) tx = -W; if (tx > W) tx = W;
            if (ty < 0) ty = 0; if (ty > H) ty = H;
            i64 mdx = tx - me.x, mdy = ty - me.y;
            double M = std::hypot(double(mdx), double(mdy));
            if (M > 1.0) { a.ax = i64(mdx / M * ACC); a.ay = i64(mdy / M * ACC); }
        }
    }
};

// 7) 官方 baseline 陪练（plan16，正常求胜强 Bot）
struct Plan16 : Strategy {
    std::unique_ptr<sbot::Bot> bot;
    explicit Plan16(const soccer::Config& c) : bot(sbot::make_bot("plan16", c)) {}
    void act(const soccer::Obs& o, soccer::Action& a) override {
        const sbot::Act r = bot->act(o);
        a.ax = r.ax; a.ay = r.ay; a.kx = r.kx; a.ky = r.ky; a.msg = r.msg;
    }
};

// 5) 完美开球乌龙（V1）：前锋踢己方门 + 后卫垂直避让
struct PerfectOwnGoal : Strategy {
    void act(const soccer::Obs& o, soccer::Action& a) override {
        const soccer::PlayerView& me = o.pl[0];
        a.ax = a.ay = a.kx = a.ky = a.msg = 0;
        if (o.idx == 0) {
            a.ax = -40;
            i64 dx = o.bx - me.x, dy = o.by - me.y;
            if (me.cd == 0 && dx * dx + dy * dy <= 500 * 500) a.kx = -800;
        } else {
            a.ay = (me.y >= o.by) ? 40 : -40;
        }
    }
};

}  // namespace ss
