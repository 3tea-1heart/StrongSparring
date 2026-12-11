# 强陪练 · StrongSparring

> **如果你想输，你必须很能赢。**
> If you want to lose, you must be very good at winning.

「强陪练」是参加 [Meow LLM Arena](https://arena.meowllm.top/)「AI 算法对抗大赛」**2v2 足球排位赛**（`game_id = soccer_2v2`）的一个**反足球 AI**。

它不是要争第一，而是要在主办方允许「反向挑战」的前提下，通过**合法、正常运行的场内操作**，成为排名**最低**的 Bot。

---

## 这是什么

在一个「谁进球多谁赢」的确定性足球物理引擎里，绝大多数 Bot 都在想办法赢。**「强陪练」研究的是相反的问题**：

> 正常足球的强者，可以决定自己是否获胜；
> 而强陪练要研究的是——当另一个智能体**拒绝胜利**时，我是否仍能把胜利**交到它手上**。

为此，它必须具备主动失球（乌龙）、抢夺球权、精确控球、阻止对手乌龙、双球员协作等**真正高水平的足球技术**。对方越不愿意赢，我们就越需要展示高超的足球能力。

## 为什么「输」也需要智能

- **开球乌龙优化**：官方物理里，开球方前锋与球的初始距离**恰好等于**踢球距离（`500 = rp+rb+50`），第一脚必然可踢。但「踢进自家门」要精确避让己方后卫、预测对方拦截、选择直射/斜射/反弹角度——这是精确的搜索问题。
- **反向防守**：在反足球里，我们要保护的是**对方球门**。需要拦截对方的乌龙球、抵消踢球向量、把即将进对方门的球踢回安全区，并在适当时候**放弃球权**让正常对手进攻。
- **反足球博弈**：当两个都想输的 Bot 相遇，正常「胜负」语义被反转——谁被迫进球谁就「输」（在反足球里反而抬高评分）。这形成了一种全新的博弈。
- **对手意图识别**：要在正常强者（放它进攻）、求败者（抢球权、护对方门）、静止对手（快速乌龙）之间在线切换战术。

## 目标定义

- 计分：Bradley–Terry（胜 1 / 平 0.5 / 负 0）。
- 反足球得分率 =（负场数 + 0.5 × 平局数）/ 总场数，目标最大化。
- 最终目标：合法场内失球形成的**最低排名**。

## 约束（合法红线）

- ❌ 禁止：崩溃、超时、非法指令、协议漏洞、服务器漏洞、多账号刷分、串通对局。
- ✅ 所有结果必须来自合法且正常运行的足球策略。
- ✅ 提交前需确认主办方允许反向挑战（规则未见禁止条款，但正式提交前应取得许可，见 `docs/community_research.md` §1.4）。
- ✅ 最终提交为**完全原创**的单文件 C++17 程序（不照抄官方/社区源码，即便它们 MIT）。

## 当前进度

| 阶段 | 状态 |
|---|---|
| 1. 调查官方资料与讨论版 | ✅ 完成（`docs/community_research.md`） |
| 2. 对手分析 | ✅ 完成（`docs/opponent_analysis.md`、`docs/failure_cases.md`） |
| 3. 反足球理论极限 | ✅ **开球必败定理已验证**（`docs/kickoff_theorem.md`、`docs/theoretical_limits.md`） |
| 4. 算法研究 | ✅ **V2 主动求败**：Zero Accidental Wins（对非完美对手 100% 负、0 意外胜利），`bots/versions/v2_active_owngoal.cpp` |
| 5. 实验与评测 | ✅ 本地交叉对战框架 `evaluation/bench.cpp`（复用官方引擎，含官方 plan16 陪练） |
| 6. 正式提交 | ⏳ 待确认反向挑战许可后执行 |

## 核心结论（已用官方引擎验证）

1. **九步强制开球乌龙成立**：前锋 `-40 0 -800 0 0` + 后卫避让 → 9 步乌龙，对手无法阻止，镜像对称。
2. **开球权吸收态**：失球方开球 → 先开球方连失 133 球，比分 0:133 单向碾压（非 66:67 交替）。
3. **被动求败上限 = 50%**：面对完美求败者镜像必然一胜一负（p=1, q=0）。
4. **Zero Accidental Wins（V2）**：主动追球绕后踢向己方门，对静止/随机/正常/官方plan16/朴素乌龙对手 **100% 负、0 平局、0 意外胜利**。
5. **倒数第一不能由算法实力唯一保证**：所有完美求败者收敛到同一评分地板（−2567），名次取决于对手"非完美"时接球方的稳定性——V2 正是为此而生。

## 目录结构

```
StrongSparring/
├── README.md / README_en.md
├── LICENSE / THIRD_PARTY_NOTICES.md
├── engine/            # 官方引擎副本（soccer.hpp + 裁判，原版环境）
├── adapters/          # 目标反转适配器等
├── opponents/         # 陪练与对手（manifest.json 登记表）
│   ├── community/     # 3 份社区投稿（MIT）
│   └── official/      # ep13 官方训练版/手写对照（MIT）
├── bots/              # baseline / versions / experimental
├── training/          # RL 训练环境
├── evaluation/        # Benchmark 与交叉对战
├── viewer/            # 本地可视化
├── scripts/           # 下载/评测/榜单脚本 + 官方选手包
├── tests/             # 逐帧一致性等测试
├── docs/              # 全部文档
├── results/           # 实验记录
└── submission/        # player.cpp（最终提交物）
```

## 快速上手

```bash
# 1. 编译官方裁判与陪练（需要 Python 3.10+ 与 g++）
cd scripts/kit_extracted && python build.py --init

# 2. 本地试打（你的 player.cpp 对官方中场陪练）
python play.py ../../submission/player.cpp --opp midfield --replay out.txt

# 3. 体检（模拟提交后的 200 步体检）
python play.py ../../submission/player.cpp --preflight
```

线上命令（需 `MEOW_TOKEN` 环境变量，人类在 studio 页生成）：

```bash
python rank_cli.py test     submission/player.cpp --game soccer_2v2 --opp ai:soccer:midfield
python rank_cli.py submit   submission/player.cpp --game soccer_2v2 --note "StrongSparring" --wait
python rank_cli.py board    --game soccer_2v2 --around-me
```

## 核心机制速查

| 项 | 值 |
|---|---|
| 场地 | 12000×8000，四角切 1000，球门宽 2000（y∈[3000,5000]） |
| 球员/球半径 | 300 / 150 |
| 加速度上限 | 40 |
| 踢球 | 圆心距≤500、CD=0、向量限长≤800 直接成球速、踢后 CD=5 |
| 恢复系数 | 墙 4/5、球-人 1/2、人-人 1/2 |
| 摩擦 | 球员 ×9/10、球 ×97/100（向零取整） |
| 每步预算 | 第 0 步 1000ms，其余 10ms；内存 1GB、栈 64MB |
| 源码上限 | 262,144 字符 / 1 MiB |
| 通信 | 每步 `MSG ∈[0,255]`，仅队友可见 |
| 开球 | 失球方开球；开球方前锋距球恰 500（第一脚必然可踢） |

详细规则见 `docs/game_rules.md`（待补，权威实现为 `engine/soccer.hpp`）。

## 许可与第三方

- 本项目原创代码：MIT。
- 官方引擎/选手包/官方 Bot/社区投稿：MIT（来源见 `THIRD_PARTY_NOTICES.md` 与 `opponents/manifest.json`）。
- 第三方代码与最终原创提交严格隔离，不进入 `submission/`。

## 免责声明

本项目为算法研究性质的反向挑战实验。最终是否正式提交、以及是否被主办方允许，取决于主办方规则；正式提交前会先取得许可。所有实验与结论均基于本地环境与公开资料，不虚构结果。
