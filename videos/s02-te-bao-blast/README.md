# S2 – Tôi là một tế bào blast

Video dọc 1080×1920, 30 fps, 45 giây. Trạng thái: bản đầy đủ, hình đã được duyệt ở bản thử.

| File | Nội dung |
|---|---|
| `shot.cpp` | Nhà máy giấy, bộ tế bào dùng chung, mốc thời gian ở đầu file |
| `sound.py` | Nhạc và hiệu ứng tổng hợp bằng code, cùng mốc với `shot.cpp` |
| `timeline.json`, `captions.py` | Chữ và nhãn giấy; báo lỗi nếu chữ tràn vùng an toàn |
| `fonts/` | Be Vietnam Pro (giấy phép OFL) |
| `nguon.md` | Nguồn y khoa |

    bash build.sh --preview 60,690   # ảnh thử
    bash build.sh                    # video đầy đủ

Cần Python có numpy và Pillow, cùng ffmpeg.
