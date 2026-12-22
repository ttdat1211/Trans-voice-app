#!/bin/bash
# Check the tools needed to render C++ videos with sound and Vietnamese captions.
ok=1
have(){ command -v "$1" >/dev/null 2>&1; }
miss(){ echo "THIẾU  $1"; echo "       macOS: $2"; echo "       Ubuntu/WSL: $3"; ok=0; }
if have clang++ || have g++; then echo "OK     trình biên dịch C++ ($(have clang++ && echo clang++ || echo g++))"
else miss "trình biên dịch C++20" "xcode-select --install" "sudo apt install clang"; fi
if have ffmpeg; then
  if ffmpeg -hide_banner -filters 2>/dev/null | grep -q drawtext; then echo "OK     ffmpeg + drawtext"
  else miss "ffmpeg có drawtext (libfreetype)" "brew reinstall ffmpeg" "sudo apt install ffmpeg"; fi
else miss "ffmpeg" "brew install ffmpeg" "sudo apt install ffmpeg"; fi
have ffprobe && echo "OK     ffprobe" || miss "ffprobe" "brew install ffmpeg" "sudo apt install ffmpeg"
if have python3; then
  python3 -c "import numpy" 2>/dev/null && echo "OK     python3 + numpy" || miss "numpy" "pip3 install numpy" "sudo apt install python3-numpy"
else miss "python3" "brew install python" "sudo apt install python3"; fi
FONT=""
for f in /usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf /Library/Fonts/Arial\ Unicode.ttf /System/Library/Fonts/Supplemental/Arial\ Bold.ttf "$HOME/Library/Fonts/DejaVuSans-Bold.ttf"; do
  [ -f "$f" ] && FONT="$f" && break
done
[ -n "$FONT" ] && echo "OK     font có dấu: $FONT" || miss "font có dấu tiếng Việt" "brew install --cask font-dejavu" "sudo apt install fonts-dejavu"
echo "       số nhân CPU: $( (nproc || sysctl -n hw.ncpu) 2>/dev/null )"
[ $ok = 1 ] && echo "Máy đã sẵn sàng." || { echo "Cài các mục THIẾU rồi chạy lại."; exit 1; }
