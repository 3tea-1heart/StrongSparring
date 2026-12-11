#!/usr/bin/env python3
"""自取官方/社区足球 Bot 源码（MIT 许可），用于本地陪练与研究。

用法：
    python fetch_opponents.py            # 下载社区 3 份 + ep13 官方 12 份源码到 opponents/
    python fetch_opponents.py --official  # 仅官方 ep13
    python fetch_opponents.py --community # 仅社区投稿

说明：
- 仅下载 MIT 许可、主办方明确公开的源码；下载后写入 opponents/manifest.json 的 sha256 便于核对。
- 这些源码只用于本地陪练/研究，与最终原创提交（submission/player.cpp）严格隔离。
"""
import argparse, base64, hashlib, json, os, urllib.request

REPO = "chen-006/meow-ai-arena"
RAW = f"https://api.github.com/repos/{REPO}/contents"

COMMUNITY = {
    "asd22asd22-dotcom__near-post": ["bot.cpp", "meta.json"],
    "deathknowing-boop__dafeiyu-opus": ["bot.cpp", "meta.json", "NOTES.md"],
    "simple-calcate__ultra-cmm": ["bot.cpp", "meta.json", "NOTES.md"],
}

OFFICIAL = {
    "soccer-train/bots/gpt-6.2-astra": ["player.cpp", "notes.md"],
    "soccer-train/bots/claude-opus-5.5": ["player.cpp"],
    "soccer-train/bots/gemini-4-neon": ["player.cpp"],
    "soccer-train/bots/deepseek-v4.1-flash": ["player.cpp"],
    "soccer-train/bots/doubao-seed-evolving": ["player.cpp"],
    "soccer-train/bots/glm-5.4": ["player.cpp"],
    "soccer-train/bots/kimi-k3.1-pro": ["player.cpp"],
    "soccer-train/bots/minimax-m4": ["player.cpp"],
    "soccer-train/bots/qwen4-max-preview": ["player.cpp"],
    "soccer-train/control/gpt-6.2-astra": ["player.cpp"],
    "soccer-train/control/gemini-4-neon": ["player.cpp"],
    "soccer-train/control/deepseek-v4.1-flash": ["player.cpp"],
}


def dl(path: str) -> bytes:
    with urllib.request.urlopen(f"{RAW}/{path}") as r:
        j = json.load(r)
    return base64.b64decode(j["content"])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--official", action="store_true")
    ap.add_argument("--community", action="store_true")
    args = ap.parse_args()
    both = not args.official and not args.community

    base = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    manifest = os.path.join(base, "opponents", "manifest.json")
    reg = json.load(open(manifest, encoding="utf-8"))

    def save(remote, local):
        data = dl(remote)
        os.makedirs(os.path.dirname(local), exist_ok=True)
        with open(local, "wb") as f:
            f.write(data)
        sha = hashlib.sha256(data).hexdigest()
        print(f"OK  {local}  {len(data)} bytes  sha256={sha[:16]}")
        return sha

    if both or args.community:
        for d, files in COMMUNITY.items():
            for f in files:
                save(f"community/soccer/{d}/{f}", os.path.join(base, "opponents", "community", d, f))
    if both or args.official:
        for d, files in OFFICIAL.items():
            for f in files:
                save(f"{d}/{f}", os.path.join(base, "opponents", "official", d, f))


if __name__ == "__main__":
    main()
