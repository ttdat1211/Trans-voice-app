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

## Tạo giọng bằng VoiceStudio

VoiceStudio chạy trên máy Windows của người làm, phiên cloud không điều khiển được. Mở một phiên Claude **trên máy đó**
(ứng dụng Claude Desktop, bật Computer use), tải nhánh này về rồi giao việc:

> Dùng skill voiceover-capcut-finish, chỉ làm bước tạo giọng. Mở VoiceStudio, chọn giọng nữ miền Bắc, ấm, tốc độ 1.0.
> Đọc nguyên văn 8 file trong videos/l01-nha-may-mau/loi-doc, mỗi file xuất một WAV vào videos/l01-nha-may-mau/giong,
> đặt tên 01.wav đến 08.wav. Làm file 01 trước cho tôi nghe, tôi duyệt giọng rồi mới làm tiếp. Không mua thêm credit.

Làm tay cũng được: dán từng file vào VoiceStudio, xuất WAV, đặt tên `01.wav` … `08.wav`.
