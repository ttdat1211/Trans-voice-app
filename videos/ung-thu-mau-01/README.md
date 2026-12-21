# Video 01 – Ung thư máu bắt đầu như thế nào?

Video dọc 9:16, 45 giây, 720×1280, 24 fps, có âm thanh. Hình dựng hoàn toàn bằng C++ (bộ render của skill `code-to-video-cpp`), âm thanh tổng hợp bằng `sound.py`.

| File | Nội dung |
|---|---|
| `cells.cpp` | Cảnh tế bào: bộ tế bào dùng chung (`redCell`, `lumpy`), dòng tế bào khỏe (`stream`), dòng tế bào bất thường phân chia (`lineage`), mốc thời gian ở đầu file |
| `sound.py` | Nhạc nền, nhịp tuần hoàn, tiếng chuông mỗi lần phân chia |
| `captions/` | Chữ trên màn hình (sửa trực tiếp file .txt) |
| `build.sh` | Render song song, ghép âm thanh và chữ |
| `nguon.md` | Nguồn cho từng khẳng định y khoa |

```bash
bash build.sh ung-thu-mau-01.mp4      # khoảng 2 phút trên 4 nhân CPU
```

Cần: clang++, ffmpeg (có drawtext), python3 + numpy, font DejaVu Sans.
Đổi thời gian một cảnh: sửa hằng số ở đầu `cells.cpp`, rồi sửa mốc tương ứng trong `sound.py` và `build.sh`.
