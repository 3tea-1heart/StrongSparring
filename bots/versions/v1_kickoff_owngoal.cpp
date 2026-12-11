// V1 · 完美开球乌龙（Perfect Kickoff Own-Goal）
// StrongSparring 求败 Bot 的第一个可运行版本。
//
// 策略（已由官方引擎逐帧验证，见 docs/kickoff_theorem.md）：
//   - 前锋(IDX=0)：够得着球且冷却就绪时，全力踢向己方球门（视野 x=0）；同时向己方球门加速。
//   - 后卫(IDX=1)：沿"远离球所在水平线"的垂直方向最大加速，避免挡住己方乌龙球路。
//
// 效果：我方先开球时，9 步内完成乌龙；失球方开球 → 开球权被吸收 → 整场连失 133 球 → 负。
//       （对方先开球时对方连失 133 球，我方胜；物理上无法阻止，故反足球得分率=50% 为被动上限。）
//
// 协议：开局 7 行参数（第 7 行 IDX），每步 6 行局面，回复 "AX AY KX KY MSG" 并 flush。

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

    long long T, LEFT, MY, OPP, MATE_MSG;
    long long bx, by, bvx, bvy;
    long long px[4], py[4], pvx[4], pvy[4], pcd[4];

    while (std::cin >> T >> LEFT >> MY >> OPP >> MATE_MSG >> bx >> by >> bvx >> bvy) {
        for (int i = 0; i < 4; ++i)
            std::cin >> px[i] >> py[i] >> pvx[i] >> pvy[i] >> pcd[i];

        const long long& mx = px[0];  // 自己
        const long long& my = py[0];
        const long long& mcd = pcd[0];

        long long ax = 0, ay = 0, kx = 0, ky = 0;

        if (IDX == 0) {
            // 前锋：向己方球门（视野 x=0）持续加速
            ax = -ACC_MAX;
            // 够得着且冷却就绪：全力水平踢向己方球门
            long long dx = bx - mx, dy = by - my;
            if (mcd == 0 && dx * dx + dy * dy <= KICK_REACH * KICK_REACH) {
                kx = -KICK_MAX;  // 向 x=0 全力
                ky = 0;
            }
        } else {
            // 后卫：沿远离球水平线的垂直方向最大加速
            ay = (my >= by) ? ACC_MAX : -ACC_MAX;
        }

        std::cout << ax << ' ' << ay << ' ' << kx << ' ' << ky << ' ' << 0 << '\n';
        std::fflush(stdout);
    }
    return 0;
}
