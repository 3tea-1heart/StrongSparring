// verify_kickoff2.cpp —— 镜像验证 + 最少步数搜索
// 验证命题 C：右队(first_kick=1)开球时，同样的"强制乌龙"是否对称成立。
// 并搜索不同踢球力度/方向下的最少乌龙步数。
#include "../engine/soccer.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace soccer;

static Action to_own(int p, i64 fax, i64 fay, i64 fkx, i64 fky) {
    Action a; a.ax = fax; a.ay = fay; a.kx = fkx; a.ky = fky; a.msg = 0;
    if (p / 2 == 1) { a.ax = -a.ax; a.kx = -a.kx; }
    return a;
}

// 场坐标下运行一次开球乌龙。kicking_team=0/1，def="away"|"idle"，opp="idle"|"chase"
// 返回：是否乌龙（对方得分）、乌龙步数（0-based）
struct R { bool own = false; int step = -1; int total_steps = 0; };
static R run(int kicking_team, u64 seed, const std::string& def, const std::string& opp, int maxsteps) {
    Config c;
    Game g(c, seed, kicking_team, false);
    int fwd = 2 * kicking_team;        // 开球方前锋
    int bak = 2 * kicking_team + 1;    // 开球方后卫
    int ofwd = 2 * (1 - kicking_team); // 对手前锋
    i64 sign = (kicking_team == 0) ? -1 : +1;  // 场坐标下"向己方球门"的 x 方向
    R r;
    for (int t = 0; t < maxsteps && !g.over; ++t) {
        Action acts[4];
        // 开球方前锋：候选策略（踢向己方球门 + 向己方球门加速）
        acts[fwd] = to_own(fwd, sign * 40, 0, sign * 800, 0);
        // 开球方后卫
        i64 bay = 0;
        if (def == "away") bay = (g.py[bak] >= g.by) ? 40 : -40;
        acts[bak] = to_own(bak, 0, bay, 0, 0);
        // 对手
        i64 oax = 0, oay = 0;
        if (opp == "chase") {
            i64 dx = g.bx - g.px[ofwd], dy = g.by - g.py[ofwd];
            double len = std::sqrt(double(dx) * dx + double(dy) * dy);
            if (len > 0) { oax = i64(40.0 * dx / len); oay = i64(40.0 * dy / len); }
        }
        acts[ofwd] = to_own(ofwd, oax, oay, 0, 0);
        acts[2 * (1 - kicking_team) + 1] = to_own(2 * (1 - kicking_team) + 1, 0, 0, 0, 0);
        int sc = g.step(acts);
        if (sc >= 0) {
            if (sc == 1 - kicking_team) { if (!r.own) r.step = t; r.own = true; }
            else { r.own = false; } // 进错门
        }
        r.total_steps = t;
    }
    return r;
}

int main(int argc, char** argv) {
    int seeds = argc > 1 ? std::atoi(argv[1]) : 200;
    // 镜像验证
    for (int k = 0; k < 2; ++k) {
        int ok = 0, first = -1, last = -1, wrong = 0;
        for (int s = 0; s < seeds; ++s) {
            R r = run(k, (u64)s, "away", "chase", 30);
            if (r.own) { ok++; if (first < 0) first = r.step; last = r.step; }
            else wrong++;
        }
        printf("[first_kick=%d away+chase] own=%.1f%%  first_goal_step=%d last=%d wrong=%d\n",
               k, 100.0 * ok / seeds, first, last, wrong);
    }
    // 最少步数搜索：不同踢球力度（单脚，水平），看是否能 < 8 步（0-based）完成
    printf("\n--- 最少步数搜索（水平踢，不同力度，seed=0, 后卫避让, 对手静止）---\n");
    for (int pw : {400, 500, 600, 700, 800}) {
        Config c;
        Game g(c, 0, 0, false);
        int step = -1;
        for (int t = 0; t < 30 && !g.over; ++t) {
            Action acts[4];
            acts[0] = to_own(0, -40, 0, -pw, 0);
            i64 bay = (g.py[1] >= g.by) ? 40 : -40;
            acts[1] = to_own(1, 0, bay, 0, 0);
            acts[2] = to_own(2, 0, 0, 0, 0);
            acts[3] = to_own(3, 0, 0, 0, 0);
            int sc = g.step(acts);
            if (sc == 1 && step < 0) step = t;
        }
        printf("  kick_power=%d -> first own-goal at step %d (1-based 第%d步)\n", pw, step, step + 1);
    }
    return 0;
}
