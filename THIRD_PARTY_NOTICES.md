# 第三方声明（Third-Party Notices）

本项目学习、引用或下载了以下第三方公开资源。它们**仅用于本地研究与陪练**，均与最终原创提交程序（`submission/player.cpp`）**严格隔离**。凡未取得再分发许可的，均不在本仓库再分发（仅提供来源与自取脚本）。

## 官方资源（Meow LLM Arena，MIT）

| 资源 | 来源 | 许可 | 用途 |
|---|---|---|---|
| 2v2 足球选手包 `kit.zip`（`soccer.hpp`、裁判、`template.cpp`、三档陪练、`train/`） | `https://arena.meowllm.top/api/rank/games/soccer_2v2/kit.zip` | MIT | 官方引擎/协议权威实现，本地评测与训练 |
| 官方开源仓库 `chen-006/meow-ai-arena`（`soccer/`、`soccer-train/`、`community/soccer/`） | `https://github.com/chen-006/meow-ai-arena` | MIT（详见仓库 `docs/open-source-scope.md` 与 `LICENSES/`） | 官方 Bot 源码、社区投稿、引擎 |
| `soccer-train/source_manifest.json` | 同上 | MIT | 官方 346 文件 SHA256 清单，用于核对下载完整性 |

> 注意：官方仓库根目录为 MIT，但个别子目录另有许可（如 `community/contests/rmuc2026/` 为非商业许可、第 4 集 diplomacy 依赖 AGPL）。本项目的 `soccer`、`soccer-train`、`community/soccer` 部分均为 MIT。

## 社区投稿 Bot（`community/soccer/`，MIT，作者已在 meta.json 声明）

| Bot | 作者 | 许可 | based_on |
|---|---|---|---|
| Near Post | asd22asd22-dotcom | MIT | 无 |
| 大肥鱼运营部-Opus5.5（C罗远射） | 大肥鱼运营部 | MIT | 无 |
| Ultra-CMM | simple-calcate | MIT | Astra V41 (bd348d0) |

## 官方 Bot（ep13，MIT）

- 训练版 9 份：`gpt-6.2-astra`、`claude-opus-5.5`、`gemini-4-neon`、`deepseek-v4.1-flash`、`doubao-seed-evolving`、`glm-5.4`、`kimi-k3.1-pro`、`minimax-m4`、`qwen4-max-preview`（各 `player.cpp`，权重内嵌）。
- 手写对照 3 份：`control/{gpt-6.2-astra, gemini-4-neon, deepseek-v4.1-flash}/player.cpp`。

## 原创性承诺

- 最终提交 `submission/player.cpp` 完全由本项目原创编写，不复制上述任何源码的大段代码或现成权重。
- 上述资源只用于：理解规则与对手、搭建本地陪练种群、训练数据生成与自博弈。
- 平台反抄袭检测（逐字节、≥95% 行相似、权重块、体检走法前 90% 相似）会严格把关；本项目主动规避。

## 不包含的内容

本仓库**不包含**：`MEOW_TOKEN`、GitHub Token、Cookie/浏览器认证、任何密钥、私有日志敏感信息、不必要的训练缓存。
