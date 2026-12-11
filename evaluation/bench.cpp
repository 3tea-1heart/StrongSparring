// bench.cpp —— 反足球交叉对战评测：量化候选 Bot 面对各对手的意外胜利/平局
// 编译：g++ -O2 -std=c++14 bench.cpp -o bench.exe
#include "../engine/soccer.hpp"
#include "strategies.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>

using namespace soccer;

static void match(ss::Strategy& A, ss::Strategy& B, int first_kick, u64 seed, i64& sA, i64& sB) {
    Config c;
    Game g(c, seed, first_kick, false);
    while (!g.over) {
        Obs o[4];
        for (int p = 0; p < 4; ++p) o[p] = g.observe(p);
        Action acts[4];
        A.act(o[0], acts[0]);
        A.act(o[1], acts[1]);
        B.act(o[2], acts[2]);
        B.act(o[3], acts[3]);
        g.step(acts);
    }
    sA = g.score[0];
    sB = g.score[1];
}

static void bench_vs(const char* cand_name, ss::Strategy& cand, const char* opp_name, ss::Strategy& opp, int seeds) {
    i64 wins = 0, draws = 0, losses = 0, gd = 0;
    for (int s = 0; s < seeds; ++s) {
        for (int fk = 0; fk < 2; ++fk) {
            i64 sA, sB;
            match(cand, opp, fk, (u64)(s * 2 + fk), sA, sB);
            gd += sA - sB;
            if (sA < sB) losses++;
            else if (sA == sB) draws++;
            else wins++;
        }
    }
    int n = seeds * 2;
    printf("  %-14s 负%4d(%.0f%%) 平%4d(%.0f%%) 胜%4d(%.0f%%) 反足球得分=%.3f 净胜球=%+.1f\n",
           opp_name, (int)losses, 100.0 * losses / n, (int)draws, 100.0 * draws / n,
           (int)wins, 100.0 * wins / n, (losses + 0.5 * draws) / n, double(gd) / n);
}

int main(int argc, char** argv) {
    int seeds = argc > 1 ? std::atoi(argv[1]) : 50;
    printf("== 交叉对战评测：%d 种子 x 换边 = %d 场/对手 ==\n", seeds, seeds * 2);
    printf("（负=达成1、平=0.5、胜=意外胜利0；目标：负率100%%、胜率0%%）\n\n");

    ss::Idle idle;
    ss::Random rnd(12345);
    ss::Normal normal;
    ss::NaiveOwnGoal naive;
    ss::PerfectOwnGoal perfect;
    soccer::Config cfg;
    ss::Plan16 plan16(cfg);

    for (int cand = 0; cand < 2; ++cand) {
        printf("【候选 %s】\n", cand == 0 ? "V1 完美开球乌龙" : "V2 主动求败");
        ss::PerfectOwnGoal v1;
        ss::ActiveOwnGoal v2;
        ss::Strategy& C = cand == 0 ? (ss::Strategy&)v1 : (ss::Strategy&)v2;
        bench_vs("V1", C, "静止 Idle", idle, seeds);
        bench_vs("V1", C, "随机 Random", rnd, seeds);
        bench_vs("V1", C, "正常 Normal", normal, seeds);
        bench_vs("V1", C, "官方plan16", plan16, seeds);
        bench_vs("V1", C, "朴素乌龙 Naive", naive, seeds);
        bench_vs("V1", C, "完美乌龙 Perfect", perfect, seeds);
        printf("\n");
    }
    return 0;
}
