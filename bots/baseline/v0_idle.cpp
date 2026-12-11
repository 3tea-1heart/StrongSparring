// V0 · 完全静止基线（Idle）
// StrongSparring 项目起点：与线上"完全不动"版本一致。
// 每步输出 0 0 0 0 0，用于验证协议、作为 V1+ 的对照基线。
//
// 协议：开局 7 行参数（第 7 行 IDX），之后每步 6 行局面，回复 "AX AY KX KY MSG" 并 flush。

#include <cstdio>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::string magic;
    long long ver = 0;
    if (!(std::cin >> magic >> ver)) return 0;

    // 开局参数（与 template.cpp 逐字段一致）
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

    long long T, LEFT, MY, OPP, MATE_MSG;
    long long bx, by, bvx, bvy;
    long long px, py, pvx, pvy, pcd;
    while (std::cin >> T >> LEFT >> MY >> OPP >> MATE_MSG >> bx >> by >> bvx >> bvy) {
        for (int i = 0; i < 4; ++i) std::cin >> px >> py >> pvx >> pvy >> pcd;
        std::cout << "0 0 0 0 0\n";
        std::fflush(stdout);
    }
    return 0;
}
