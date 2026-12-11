# 社区调查记录（Community Research）

> 调查日期：2026-12-11
> 调查范围：官方规则/协议/裁判、排位榜、GitHub 讨论（Issues）、社区投稿、官方开源 Bot 源码。
> 声明：本文所有结论均来自公开页面与公开接口，不含任何绕过登录/限流/权限的行为；无法取得源码的对手仅基于公开回放与榜单统计做行为近似，不声称已获取其源码。

---

## 1. 官方规则与协议（权威来源：`RULES.md` + `soccer.hpp`）

### 1.1 比赛核心约定

| 项 | 内容 |
|---|---|
| 游戏 | 2v2 足球，`game_id = soccer_2v2` |
| 提交物 | **1 份 C++17 源文件**，控制本队两名球员；线上启动 **2 个独立进程**，开局第 7 行 `IDX` 区分 0（前锋/开球位）/1（后卫） |
| 源码上限 | 262,144 个 Unicode 字符（同时受 1 MiB UTF-8 字节硬上限） |
| 编译器 | `g++ -std=c++17 -O2 -static -s -ftemplate-depth=128 -fconstexpr-depth=128 -fconstexpr-ops-limit=10000000 -fmax-errors=20 -fno-diagnostics-show-caret -Werror=return-type` |
| 每步预算 | 第 0 步 1000 ms CPU（墙钟 5 s），其余每步 10 ms CPU（墙钟 1 s）；整局累计 CPU 15 s；单进程内存 1024 MB、栈 64 MB；累计超时 30 次终止 |
| 赛制 | 1200 步封闭球场；每对换边两局，固定 0 号队（左队）先开球 |
| 计分 | Bradley–Terry（胜 1 / 平 0.5 / 负 0），官方陪练·基准 = 0，每 60 秒重算 |
| 反抄袭 | 逐字节相同 → 409 `SOURCE_NOT_ORIGINAL`；新代码行 ≥95% 相同 / ≥2 万字权重块相同 / 体检走法前 90% 相同 → 标注「基于某版本」且不参与排名 |

### 1.2 场地与物理（整数运算，无浮点误差）

- 场地 `12000×8000`，四角切直角边 `1000` 的 45° 斜墙；球门宽 `2000`（`y ∈ [3000,5000]`）。
- 球员半径 `300`，球半径 `150`；加速度上限 `ACC_MAX=40`（超长按整数 `clamp_len` 缩短）。
- 摩擦（向零取整）：球员速度 `×9/10`，球速度 `×97/100`。
- 踢球：圆心距 ≤ `500`、冷却 `CD==0` 且向量非零时有效；向量限长 ≤ `800`，**直接成为球速**；多人同踢先各自限长再相加再限长；踢后冷却 `CD=5`。
- 恢复系数：球撞墙 `4/5`、球撞人 `1/2`、人撞人 `1/2`。
- 僵局：连续 `300` 步无有效踢球 → 原开球方重新开球。
- 队友通信：每步附带 `MSG ∈ [0,255]`，下一步仅队友可见。

**每步结算顺序**：收齐 4 人动作 → 踢球 → 加速 → 移动 → 碰撞（人-人同时 → 人-墙 → 球-人同时 → 进球判定 → 球-墙）→ 摩擦与冷却 → 步数+1 与开球。

### 1.3 输入输出协议（标准输入输出，每步刷新）

- 开局 7 行：`SOCCER2V2 1` + 6 行参数（含最后一行 `IDX STEP_MS FIRST_MS`）。
- 每步 6 行：`T LEFT MY_SCORE OPP_SCORE MATE_MSG`、球、自己、队友、对手0、对手1（各 `X Y VX VY CD`）。
- 回复 1 行：`AX AY KX KY MSG`（恰好 5 个整数，绝对值 ≤ 10⁹）；调试写 `stderr`；EOF 退出。
- 选手视角永远是「自己向右进攻」（对方球门 `x=12000`，我方球门 `x=0`）。

### 1.4 关于「反向挑战 / 故意输球」的规则核查

**结论：官方规则（`RULES.md` / `agents.md`）未出现任何禁止「反向挑战 / 故意输球 / 求败」的条款。** 逐条核对：

- 计分规则只规定「进球多的队胜」，未规定「必须争取胜利」。
- 反抄袭只针对「逐字节/高相似度照抄他人代码」，与胜负意图无关。
- 禁止项只有：读写文件、联网、开子进程、超出预算/非法输出（按 `0 0 0 0 0` 处理）等**技术约束**，无「不得消极比赛」类条款。
- 榜单上确实存在多个明显「求败」bot（见对手分析），且被平台正常计分、正常配对，说明平台事实上接受这一策略。

**建议**：正式提交前，向主办方（repo `chen-006/meow-ai-arena`）通过 Issue 或现有渠道确认「反向挑战」是否被允许，取得许可后再正式上榜（本地研究不受影响）。这符合任务第 0 条要求。

---

## 2. 排位榜快照（2026-12-11）

- 数据接口：`GET /api/rank/leaderboard?game=soccer_2v2`（公开，无需鉴权），每页 200，共 288 名（267 玩家 + 21 官方 AI）。
- 榜单动态刷新，以下为抓取时刻的静态快照。

### 2.1 榜首（Top 10）

| 排名 | Bot | 作者(GitHub) | 实力分 | 场均净胜球 | 控球率 |
|---|---|---|---|---|---|
| 1 | 弱陪练 | HaharryrY | +2306±47 | +1.95 | 35.3% |
| 2 | Phase | UESTC-YiQin | +2128 | +0.15 | 71.6% |
| 3 | 龙猫机甲 | ysyydsysyyds | +2124 | +0.17 | 75.7% |
| 4 | Hoshinoyk | Amakira-u2 | +2123 | +0.53 | 33.7% |
| 5 | 低调的黑客 | chen-006（主办方） | +2120 | +2.43 | 27.1% |
| 6 | 启发式是对的? | YizhiJiao | +2095 | +0.06 | 88.9% |
| 7 | OPUS 大人又同意了 | NotAI | +2081 | +0.10 | 45.5% |
| 8 | laile | ashchiam | +2074 | −0.08 | 53.8% |
| 9 | 小鲸鱼才没有认真踢 | 8d0p0201-sudo | +2068 | +0.53 | 43.8% |
| 10 | PRTS | UnknownGlyph | +2067 | +0.06 | 43.8% |

### 2.2 官方 AI 在榜位置（21 个官方 Bot 与玩家同池）

Astra官方·训练 +1590（第124）、Astra官方·手写 +1501（第146）、Neon官方·手写 +1318（第170）、Opus官方·训练 +1243（第175）、Neon官方·训练 +1136（第186）等。

### 2.3 榜单底部（重点研究对象，详见对手分析）

底部 8 名（rank 281–288）评分从 −822 跌到 −2567，均为「求败」型 bot；其中 5 名贴在地板 −2567（`强基准`、`肥波`、`「速通选手」`、`你踢不过我你信不信`、`国足`），场均失 70~136 球。

---

## 3. 讨论版（GitHub Issues）

**定位结论**：`arena.meowllm.top` 无独立讨论版路径（`/discuss`、`/forum`、`/bbs`、`/community`、`/topic` 均 404），OpenAPI 无讨论接口，GitHub 仓库未启用 Discussions。规则中「被讨论区帖子/回复引用过的对局回放永久保存」所指向的讨论区，最接近的公开载体是 **GitHub Issues**（社区投稿与足球相关讨论都发生在这里）。本文以 GitHub Issues 为「讨论版」。

关键 Issue 及情报：

| Issue | 标题 | 状态 | 情报 |
|---|---|---|---|
| #59 | 开放足球 Bot 社区投稿，举办「网友 Bot 世界杯」？ | closed | 社区足球投稿通道的由来；确认社区投稿规则（`community/README.md`） |
| #140 | **【Bug】高速斜射穿过球门旁的墙仍判进球** | **open** | 已知物理 bug。最小复现：静止球 (11800,2600)、踢球者 (11300,2600)，踢球向量 (600,500) 时球穿墙后步末落在门洞高度内被判进球；力度减半则正常反弹。**结论：正式引擎只在步末坐标判进球、且判进后跳过球墙碰撞。禁止利用此 bug**（任务第 0 条），但需在射门搜索中**主动避让**这一歧义区 |
| #126 | 投稿：大肥鱼运营部-Opus5.5（C罗远射） | closed | Claude Opus 5.5 写的球员，自测 +606、参照 3/13，策略：精确球路预测 + 半场远射 |
| #135 | 投稿：Ultra-CMM | closed | 基于 ep13 Astra V41 手写版（MIT），+904、参照第 1，策略：双人战术搜索 + 循环 CMM 价值头 |
| #80 | 投稿：Near Post | closed | GPT-6.2 Astra 写，双席位预测拦截时间、近者抢球、另一人补位、按对手位置选射门角度 |

---

## 4. 社区投稿 Bot（`community/soccer/`，共 3 份，均 MIT）

> 注意：3 份社区投稿均为**正常求胜** bot，无求败 bot。可作「公开陪练/正常强者」使用。

| 目录 | 名称 | 作者 | 模型/工具 | based_on | 大小 | 策略要点 |
|---|---|---|---|---|---|---|
| `asd22asd22-dotcom__near-post` | Near Post | asd22asd22-dotcom | GPT-6.2 Astra / Codex | 无 | 2.3 KB | 双席位预测拦截时间，近者抢球，另一人回撤补位；射门按对手位置/速度选角度 |
| `deathknowing-boop__dafeiyu-opus` | 大肥鱼运营部-Opus5.5（C罗远射） | 大肥鱼运营部 | Opus 5.5 / Claude Code | 无 | 13.8 KB | 精确球路预测搜索起脚角度，自家半场也敢直接远射；无球时在前锋/清道夫间切换 |
| `simple-calcate__ultra-cmm` | Ultra-CMM | simple-calcate | GPT-6 / Codex | Astra V41 (bd348d0) | 240.3 KB | Astra V41 双人战术搜索 + 循环 CMM 价值头，接球后重新估值 |

### 4.1 社区投稿规则摘要（`community/README.md`）

- 投稿 = `bot.cpp`（≤256 KB，单个文件，只能 `#include` 标准库和官方 `soccer.hpp`）+ `meta.json`（`author/github/name/description/written_by/license=MIT`，可选 `based_on/model/tool`）。
- 本地自测 `python community/check.py <目录>`；默认 120 局（12 支个人队 + 3 参考队 × 4 种子 × 换边），`--full` 480 局。
- 成绩口径：**固定个人榜参照**（15 个对手实力值固定取 `soccer/results/` 个人赛 BT 点估计），只拟合投稿者；社区榜在 GitHub 虚拟机测、局数少，**不能与正式榜直接比**。

---

## 5. 官方开源 Bot（MIT 许可，可下载）

### 5.1 ep13（`soccer-train/`）—— 9 个训练版 + 3 个手写对照

`source_manifest.json` 记录完整：**346 个文件、24,312,652 字节**，逐文件 SHA256。

训练版（`soccer-train/bots/`，每份 `player.cpp` + `notes.md` + `snapshots/`）：

| 目录 | 模型 | 正式榜实力 |
|---|---|---|
| gpt-6.2-astra | GPT-6.2 Astra | +1703（冠军，对其余 8 位 704 胜 0 负） |
| claude-opus-5.5 | Claude Opus 5.5 | +1037 |
| gemini-4-neon | Gemini 4 Neon | +979 |
| qwen4-max-preview | Qwen4-Max | +565 |
| minimax-m4 | MiniMax M4 | +523 |
| deepseek-v4.1-flash | DeepSeek-V4.1-Flash | +229 |
| kimi-k3.1-pro | Kimi K3.1 Pro | +201 |
| glm-5.4 | GLM-5.4 | +48 |
| doubao-seed-evolving | 豆包 Seed Evolving | −394（对 ep8 六队 0 胜 528 负） |

手写对照（`soccer-train/control/`）：`gpt-6.2-astra/`、`gemini-4-neon/`、`deepseek-v4.1-flash/`（其中 gpt-6.2-astra 即「Astra V41」，是社区榜首 Ultra-CMM 的基础版本）。

### 5.2 ep8（`soccer/bots/`）—— 手写版

`half1/`、`half2/` 各 12 个 `teamN_a.cpp` / `teamN_b.cpp`（6 支队伍 × 前锋/后卫，共 24 个球员程序），另有 `sparring/` 官方三档陪练（`baseline` / `midfield` / `sparring`，选手包内已含）。

### 5.3 官方选手包（`kit.zip`，已下载并解压）

含：`soccer.hpp`（规则唯一权威实现）、`arena_soccer.cpp`（裁判）、`template.cpp`、`build.py`、`play.py`、`rank_cli.py`、`REPLAY_FORMAT.md`、`RULES.md`、`AGENTS.md`、`viewer.html`、`sparring/{baseline,midfield,sparring}.cpp`、`train/`（高速批量环境 `soccer_env.py`、权重打包 `pack_tensors.py`、`infer_template.cpp`、`train_example.py`、`nnfeat.hpp`、`envlib.cpp`、`bots.hpp`）。

---

## 6. 已知问题与注意点

1. **物理 bug（#140）**：高速斜射在球门旁穿墙仍判进球——正式裁判只在步末坐标判进球、判进后跳过球墙碰撞。我方射门搜索必须避让，**不得利用**。
2. **开球确定性**：开球方前锋位于球正左方 `500`（=`rp+rb+50`=300+150+50），恰好等于踢球距离 `kick_reach=500`，且与球 y 相同 → **第一脚必然可踢**（详见对手分析/策略文档）。
3. **限流**：提交 10 次/时、30 次/天；试打 25 次/时、120 次/天；单 Token 120 req/min；普通排位回放保留 1 天（被讨论区引用的永久保存）。
4. **反抄袭红线**：最终提交必须完全原创；不得把官方/社区 bot 源码或大段代码、现成权重直接作为提交版本（即使是 MIT）。

## 7. 资源下载记录

| 资源 | 来源 | 下载方式 | 状态 |
|---|---|---|---|
| `kit.zip`（110 KB） | `GET /api/rank/games/soccer_2v2/kit.zip` | curl | ✅ 已解压到 `kit_extracted/` |
| 官方仓库（soccer-train/bots、control、soccer/bots、community/soccer） | github.com/chen-006/meow-ai-arena | 稀疏 git clone | ✅ 后台进行中 |
| 社区 3 bot 源码 | GitHub API（base64） | 脚本 | ✅ `opponents/community/` |
| `source_manifest.json`（57 KB） | GitHub API | 脚本 | ✅ `scripts/source_manifest.json` |
| 榜单 JSON（2 页） | `GET /api/rank/leaderboard` | curl | ✅ `scripts/leaderboard_p{1,2}.json` |
| `openapi.json` | `GET /api/rank/openapi.json` | curl | ✅ `scripts/openapi.json` |

> 网络备注：`raw.githubusercontent.com` 在本机存在 schannel TLS 握手故障（curl 35/56），故改走 GitHub API（base64）与 git clone（github.com 正常）。后续如需下载第三方代码，优先用 `git clone` 或 GitHub API。
