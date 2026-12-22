# L1: Trà sữa có gây ung thư máu không? (16:9, khoảng 11 phút 23 giây)

**Trạng thái: hình đã duyệt, chờ giọng đọc.** Mốc thời gian hiện là ước tính. Đặt đủ 8 file vào `giong/` rồi chạy `bash build.sh`:
hình tự khớp theo giọng, ra `l01-nha-may-mau.mp4` và `.srt`. Render đầy đủ mất khoảng 80 phút trên máy 4 nhân; bị ngắt thì chạy lại là làm tiếp.

| File | Việc |
|---|---|
| `loi-doc.md`, `loi-doc/01…08.txt` | Lời đọc đã duyệt, mỗi file một phần |
| `moc.py` | Tính mốc từng đoạn; tự lấy theo giọng thật khi có `giong/01.wav … 08.wav` |
| `chu.py` | Chữ in trên đồ vật giấy |
| `shot.cpp`, `nhamay.hpp` | Tám cảnh |
| `timeline.json`, `captions.py` | Chữ và nguồn trên màn hình, đặt theo phần và đoạn |
| `sound.py` | Nhạc, tiếng giấy, trộn dưới giọng |
| `phude.py` | Phụ đề `.srt` từ lời đọc |
| `build.sh` | `--anh 7,86` xem ảnh thử; `--doan 232 13 thu.mp4` xem đoạn thử |

## Tạo giọng và render

Làm trên máy của người dùng, theo `.claude/skills/lam-video/may-cuc-bo.md`. Giọng: hồ sơ "Doctor" trong VoiceStudio.
Đọc nguyên văn từng file trong `loi-doc/`, xuất `giong/01.wav` … `giong/08.wav`, rồi chạy nền `bash build.sh`.
