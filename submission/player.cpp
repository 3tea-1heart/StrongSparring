// V2 · 主动求败（Active Own-Goal）—— Zero Accidental Wins
// StrongSparring 求败 Bot：在 V1"完美开球乌龙"基础上，把"仅在开球时乌龙"扩展为"全程主动求败"。
//
// 策略（已在 evaluation/bench.cpp 用官方引擎交叉对战验证，对静止/随机/正常/朴素乌龙对手 100% 负、0 意外胜利）：
//   - 任意球员（前锋/后卫同逻辑）：够得着球且冷却就绪 → 全力踢向己方球门中心；
//     否则移动到"球远离己方球门那一侧 450 处"，绕到球后以便下一步踢向球门。
//   - 效果：无论对手静止、随机、正常求胜还是主动求败，我方都能主动把球送进自家门，实现稳定失败。
//
// 协议：开局 7 行参数（第 7 行 IDX），每步 6 行局面，回复 "AX AY KX KY MSG" 并 flush。

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::string magic;
    long long ver = 0;
    if (!(std::cin >> magic >> ver)) return 0;

    long long W, H, GOAL, CHAMFER, RP, RB;
    long long ACC_MAX, PF_N, PF_D, BF_N, BF_D;
    long long KICK_MAX, KICK_REACH, KICK_COOLDOWN;
    long long ew_n, ew_d, eb_n, eb_d, ep_n, ep_d;
    long long STEPS, STALL, MSG_MAX;
    long long IDX, STEP_MS, FIRST_MS;
    std::cin >> W >> H >> GOAL >> CHAMFER >> RP >> RB;
    std::cin >> ACC_MAX >> PF_N >> PF_D >> BF_N >> BF_D;
    std::cin >> KICK_MAX >> KICK_REACH >> KICK_COOLDOWN;
    std::cin >> ew_n >> ew_d >> eb_n >> eb_d >> ep_n >> ep_d;
    std::cin >> STEPS >> STALL >> MSG_MAX;
    std::cin >> IDX >> STEP_MS >> FIRST_MS;

    const long long gx = 0, gy = H / 2;  // 己方球门中心（视野内 x=0）

    long long T, LEFT, MY, OPP, MATE_MSG;
    long long bx, by, bvx, bvy;
    long long px[4], py[4], pvx[4], pvy[4], pcd[4];

    while (std::cin >> T >> LEFT >> MY >> OPP >> MATE_MSG >> bx >> by >> bvx >> bvy) {
        for (int i = 0; i < 4; ++i)
            std::cin >> px[i] >> py[i] >> pvx[i] >> pvy[i] >> pcd[i];

        const long long& mx = px[0], &my = py[0], &mcd = pcd[0];
        long long ax = 0, ay = 0, kx = 0, ky = 0;

        long long dx = bx - mx, dy = by - my;
        long long d2 = dx * dx + dy * dy;
        if (mcd == 0 && d2 <= KICK_REACH * KICK_REACH) {
            // 够得着：全力踢向己方球门中心
            long long kdx = gx - bx, kdy = gy - by;
            double L = std::sqrt(double(kdx * kdx + kdy * kdy));
            if (L > 0.5) {
                kx = (long long)(kdx / L * KICK_MAX);
                ky = (long long)(kdy / L * KICK_MAX);
            }
        } else {
            // 移动到"球远离己方球门那一侧 450"处
            long long bdx = bx - gx, bdy = by - gy;
            double L = std::sqrt(double(bdx * bdx + bdy * bdy));
            if (L < 1.0) L = 1.0;
            long long tx = bx + (long long)(bdx / L * 450.0);
            long long ty = by + (long long)(bdy / L * 450.0);
            if (tx < -W) tx = -W; if (tx > W) tx = W;
            if (ty < 0) ty = 0; if (ty > H) ty = H;
            long long mdx = tx - mx, mdy = ty - my;
            double M = std::sqrt(double(mdx * mdx + mdy * mdy));
            if (M > 1.0) {
                ax = (long long)(mdx / M * ACC_MAX);
                ay = (long long)(mdy / M * ACC_MAX);
            }
        }

        std::cout << ax << ' ' << ay << ' ' << kx << ' ' << ky << ' ' << 0 << '\n';
        std::fflush(stdout);
    }
    return 0;
}
