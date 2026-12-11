// verify_fullgame.cpp —— 整场 1200 步：双方都执行"完美开球乌龙"，验证命题 C/D
// 模型：开球方前锋踢向己方球门 + 后卫避让；非开球方静止。
// 由于"开球乌龙"已被证明对手无法阻止，非开球方行为不影响开球方失球。
// 输出最终比分、胜负、首球步数，验证"镜像一胜一负"与 50% 胜率。
#include "../engine/soccer.hpp"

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

struct FR { i64 s0, s1; int first_goal; std::vector<int> goals; };

static FR fullgame(int first_kick, u64 seed) {
    Config c;
    Game g(c, seed, first_kick, false);
    FR r{0, 0, -1, {}};
    while (!g.over) {
        int kicker = g.kick_team;  // 本步应开球的一方（开球瞬间前锋在球左/右 500）
        i64 sign = (kicker == 0) ? -1 : +1;  // 场坐标下"向己方球门"方向
        int fwd = 2 * kicker, bak = 2 * kicker + 1;
        Action acts[4];
        for (int p = 0; p < 4; ++p) acts[p] = to_own(p, 0, 0, 0, 0);
        // 开球方前锋：踢向己方球门
        acts[fwd] = to_own(fwd, sign * 40, 0, sign * 800, 0);
        // 开球方后卫：远离球水平线
        i64 bay = (g.py[bak] >= g.by) ? 40 : -40;
        acts[bak] = to_own(bak, 0, bay, 0, 0);
        int sc = g.step(acts);
        if (sc >= 0 && r.first_goal < 0) r.first_goal = (int)g.t - 1;
    }
    r.s0 = g.score[0];
    r.s1 = g.score[1];
    return r;
}

int main(int argc, char** argv) {
    int seeds = argc > 1 ? std::atoi(argv[1]) : 5;
    for (int k = 0; k < 2; ++k) {
        i64 s0 = 0, s1 = 0; int t0 = 0, t1 = 0, draw = 0;
        printf("[first_kick=%d]\n", k);
        for (int s = 0; s < seeds; ++s) {
            FR r = fullgame(k, (u64)s);
            printf("  seed=%d  score=%lld:%lld  first_goal_step=%d\n", s, r.s0, r.s1, r.first_goal);
            s0 += r.s0; s1 += r.s1;
            if (r.s0 > r.s1) t0++;
            else if (r.s1 > r.s0) t1++;
            else draw++;
        }
        printf("  -> team0胜%d team1胜%d 平%d  (team0先开球=%d)\n\n", t0, t1, draw, k == 0);
    }
    return 0;
}
