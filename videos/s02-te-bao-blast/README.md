# S2 – Tôi là một tế bào blast

Video dọc 1080×1920, 30 fps, 45 giây. Trạng thái: **bản thử, chờ duyệt**; `sound.py` còn là mẫu, chưa khớp cảnh.

| File | Nội dung |
|---|---|
| `shot.cpp` | Nhà máy giấy, bộ tế bào dùng chung, mốc thời gian ở đầu file |
| `timeline.json`, `captions.py` | Chữ và nhãn giấy; báo lỗi nếu chữ tràn vùng an toàn |
| `fonts/` | Be Vietnam Pro (giấy phép OFL) |
| `nguon.md` | Nguồn y khoa |

    bash build.sh --preview 60,690   # ảnh thử
    bash build.sh                    # video đầy đủ

Cần Python có numpy và Pillow, cùng ffmpeg.
