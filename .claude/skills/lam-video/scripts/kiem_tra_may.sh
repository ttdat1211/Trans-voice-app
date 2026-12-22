#!/bin/bash
# Kiểm tra máy đã đủ công cụ chưa. Chỉ xem, không cài gì.  bash kiem_tra_may.sh
. "$(dirname "$0")/may.sh"
thieu=0; co() { echo "  có     $1"; }; mat() { echo "  THIẾU  $1  ->  $2"; thieu=1; }
echo "Máy: $(uname -s), $(nproc 2>/dev/null || sysctl -n hw.ncpu) luồng CPU"
[ -n "$CXX" ] && co "trình biên dịch C++" || mat "g++" "winget install BrechtSanders.WinLibs.POSIX.UCRT"
command -v ffmpeg >/dev/null && co ffmpeg || mat ffmpeg "winget install Gyan.FFmpeg"
if python3 -c "import sys" 2>/dev/null; then co python
  for m in numpy PIL; do python3 -c "import $m" 2>/dev/null && co "python: $m" || mat "python: $m" "python -m pip install numpy pillow"; done
else mat python "winget install Python.Python.3.13"; fi
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
if [ -n "$CXX" ]; then                              # biên dịch thật và kiểm tra khung hình không bị hỏng byte
  printf '#include <cstdio>\nint main(){for(int i=0;i<3000;i++)std::putchar(i%%2?10:13);}\n' > "$T/a.cpp"
  if "$CXX" -std=c++20 "$T/a.cpp" -o "$T/a" && [ "$("$T/a" | wc -c)" -eq 3000 ]; then co "biên dịch và xuất khung hình"; else mat "biên dịch thử" "xem lỗi ở trên"; fi
fi
if curl -s -m 5 http://127.0.0.1:3900/health >/dev/null; then co "VoiceStudio đang chạy"; else echo "  chưa   VoiceStudio  ->  mở ứng dụng VoiceStudio khi cần tạo giọng"; fi
[ $thieu = 0 ] && echo "Đủ để dựng video." || { echo "Cài các mục THIẾU, mở lại cửa sổ rồi chạy lại."; exit 1; }
