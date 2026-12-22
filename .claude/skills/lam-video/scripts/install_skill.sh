#!/bin/bash
# Install code-to-video-cpp (MIT, petergpt/cpp-3d-styles) into a project.
# Usage: bash install_skill.sh <project-dir> [--with-workflow]
set -euo pipefail
DEST=${1:?Cách dùng: install_skill.sh <thư-mục-dự-án> [--with-workflow]}
WITH=${2:-}
HERE=$(cd "$(dirname "$0")/.." && pwd)            # .../skills/lam-video
SKILLS=$(dirname "$HERE")                          # .../skills
mkdir -p "$DEST/.claude/skills"
DEST=$(cd "$DEST" && pwd)
if [ -f "$DEST/.claude/skills/code-to-video-cpp/SKILL.md" ]; then
  echo "Đã có code-to-video-cpp trong $DEST"
elif [ -f "$SKILLS/code-to-video-cpp/SKILL.md" ] && [ "$SKILLS" != "$DEST/.claude/skills" ]; then
  cp -r "$SKILLS/code-to-video-cpp" "$DEST/.claude/skills/"
  echo "Đã chép code-to-video-cpp từ $SKILLS"
else
  TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
  git clone -q --depth 1 https://github.com/petergpt/cpp-3d-styles "$TMP/src"
  cp -r "$TMP/src/skills/code-to-video-cpp" "$DEST/.claude/skills/"
  cp "$TMP/src/LICENSE" "$DEST/.claude/skills/code-to-video-cpp/LICENSE"
  echo "Đã tải code-to-video-cpp từ GitHub (commit $(git -C "$TMP/src" rev-parse --short HEAD))"
fi
[ -f "$DEST/.claude/skills/code-to-video-cpp/LICENSE" ] || echo "CẢNH BÁO: thiếu LICENSE MIT, hãy chép LICENSE của petergpt/cpp-3d-styles vào thư mục skill."
if [ "$WITH" = "--with-workflow" ] && [ "$HERE" != "$DEST/.claude/skills/lam-video" ]; then
  cp -r "$HERE" "$DEST/.claude/skills/" && echo "Đã chép skill lam-video"
fi
touch "$DEST/.gitignore"
grep -qx '\*.mp4' "$DEST/.gitignore" || echo '*.mp4' >> "$DEST/.gitignore"
( cd "$DEST/.claude/skills/code-to-video-cpp" && python3 scripts/styles.py find "light on water" >/dev/null ) \
  && echo "styles.py chạy được." || { echo "styles.py lỗi, kiểm tra python3."; exit 1; }
echo "Xong. Mở Claude Code trong $DEST, phiên mới sẽ nạp skill."
