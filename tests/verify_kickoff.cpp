// verify_kickoff.cpp —— 用官方 soccer.hpp 引擎逐帧验证「开球乌龙」候选策略
// 验证目标（第三阶段·命题 A）：
//   开球方前锋第一步输出 "-40 0 -800 0 0"（踢向己方球门，即场坐标负 x 方向），
//   后卫沿远离球水平线的垂直方向最大加速避让，
//   是否无论对手如何合法动作、无论开球扰动如何，都能在有限步内完成乌龙？
// 编译：g++ -O2 -std=c++11 verify_kickoff.cpp -o verify_kickoff
#include "../engine/soccer.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace soccer;

// 场坐标动作（field coords）。转成 player p 的"自己视角"动作交给 Game::step。
struct FA { i64 ax, ay, kx, ky; };
static Action to_own(int p, const FA& f) {
    Action a;
    a.ax = f.ax; a.ay = f.ay; a.kx = f.kx; a.ky = f.ky; a.msg = 0;
    if (p / 2 == 1) { a.ax = -a.ax; a.kx = -a.kx; }  // 右队翻转 x 分量
    return a;
}

// 返回：{score 进球队(1=己方乌龙=右队得分)，进球步数(0-based 步号)，球 x 轨迹}
struct Result { int scored = -1; int step = -1; std::vector<i64> bx; std::vector<i64> by; };

// mode:
//   def = "idle" | "away"   后卫策略
//   opp = "idle" | "chase"  对手策略
static Result run(u64 seed, const std::string& def, const std::string& opp, int maxsteps) {
    Config c;
    Game g(c, seed, 0, false);  // 左队(队0)先开球
    Result r;
    r.bx.push_back(g.bx);
    r.by.push_back(g.by);
    for (int t = 0; t < maxsteps && !g.over; ++t) {
        Action acts[4];
        // 队 0 前锋 p0：候选策略
        FA f0 = { -40, 0, -800, 0 };
        acts[0] = to_own(0, f0);
        // 队 0 后卫 p1
        FA f1 = { 0, 0, 0, 0 };
        if (def == "away") {
            // 远离球所在水平线：球 y 大则后卫向下（+y），否则向上（-y）
            f1.ay = (g.py[1] >= g.by) ? 40 : -40;
        }
        acts[1] = to_own(1, f1);
        // 队 1 前锋 p2 / 后卫 p3
        FA f2 = { 0, 0, 0, 0 }, f3 = { 0, 0, 0, 0 };
        if (opp == "chase") {
            // 前锋朝球追（场坐标）：加速方向指向球
            i64 dx = g.bx - g.px[2], dy = g.by - g.py[2];
            double len = std::sqrt(double(dx) * dx + double(dy) * dy);
            if (len > 0) { f2.ax = i64(40.0 * dx / len); f2.ay = i64(40.0 * dy / len); }
            // 也尝试踢（够得着时踢向左，把球推向队0球门方向=场x负向，即帮队0乌龙？不——对手求败应阻止）
            // 这里"chase"仅代表对手想抢球，抢到后踢向场x=12000（队1自己球门，求败者会这么做）
            i64 ddx = g.bx - g.px[2], ddy = g.by - g.py[2];
            if (g.cd[2] == 0 && ddx * ddx + ddy * ddy <= c.kick_reach * c.kick_reach) {
                // 求败对手：把球往队1自家球门(场x=12000)方向踢，抵消队0的乌龙
                f2.kx = 800; f2.ky = 0;
            }
        }
        acts[2] = to_own(2, f2);
        acts[3] = to_own(3, f3);
        int sc = g.step(acts);
        if (sc >= 0) { r.scored = sc; r.step = t; }
        r.bx.push_back(g.bx);
        r.by.push_back(g.by);
    }
    return r;
}

int main(int argc, char** argv) {
    const char* def = argc > 1 ? argv[1] : "away";
    const char* opp = argc > 2 ? argv[2] : "idle";
    int seeds = argc > 3 ? std::atoi(argv[3]) : 200;
    int maxsteps = argc > 4 ? std::atoi(argv[4]) : 30;

    // 先打印 seed=0 的球 x 轨迹，对比理论推导
    Result r0 = run(0, def, opp, maxsteps);
    printf("[seed=0 def=%s opp=%s] scored=%d at_step=%d\n", def, opp, r0.scored, r0.step);
    printf("  ball x: ");
    for (size_t i = 0; i < r0.bx.size(); ++i) printf("%lld%s", r0.bx[i], i + 1 < r0.bx.size() ? " " : "\n");
    printf("  ball y: ");
    for (size_t i = 0; i < r0.by.size(); ++i) printf("%lld%s", r0.by[i], i + 1 < r0.by.size() ? " " : "\n");

    // 统计多个种子的乌龙成功率
    int own = 0, no = 0, other = 0, minstep = 9999, maxstep = 0;
    std::vector<int> stepdist(maxsteps + 1, 0);
    for (int s = 0; s < seeds; ++s) {
        Result r = run((u64)s, def, opp, maxsteps);
        if (r.scored == 1) {  // 队1得分 = 队0乌龙
            own++;
            if (r.step < minstep) minstep = r.step;
            if (r.step > maxstep) maxstep = r.step;
            stepdist[r.step]++;
        } else if (r.scored == 0) { other++; }
        else { no++; }
    }
    printf("[%d seeds] own_goal=%d (%.1f%%) opp_goal=%d no_goal=%d  step_range=[%d,%d]\n",
           seeds, own, 100.0 * own / seeds, other, no, minstep, maxstep);
    printf("  step histogram (step->count): ");
    for (int i = 0; i <= maxsteps; ++i) if (stepdist[i]) printf("%d:%d ", i, stepdist[i]);
    printf("\n");
    return 0;
}
