# Nạp ở đầu mọi build.sh (sau khi cd vào thư mục video). Trên Windows (Git Bash) chỉnh đường dẫn,
# python và trình biên dịch cho hợp; trên Linux/macOS không đổi gì ngoài việc chọn trình biên dịch.
duong() { printf '%s' "$1"; }                       # đường dẫn mà ffmpeg/python đọc được
CXX=$(command -v clang++ || command -v g++ || true)
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*)
  export PYTHONUTF8=1 PYTHONIOENCODING=utf-8
  duong() { cygpath -m "$1"; }
  mktemp() { cygpath -m "$(command mktemp "$@")"; }
  PY_MAY=python; command python -c '' 2>/dev/null || PY_MAY=py
  python3() { command "$PY_MAY" "$@" | tr -d '\r'; } # Windows in \r\n làm hỏng phép tính của bash
  CXX_GOC=$(command -v g++ || true)                 # clang++ của Visual Studio không dùng được ở đây
  may_bien_dich() { "$CXX_GOC" -static -include "$(cygpath -m "$MAY_DIR")/nhi_phan.hpp" "$@"; }
  CXX=$CXX_GOC; [ -z "$CXX_GOC" ] || CXX=may_bien_dich;;
esac
MAY_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
