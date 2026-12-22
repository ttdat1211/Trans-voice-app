---
name: lam-video
description: Quy trình trọn gói làm video 3D bằng C++ cho một dự án mới với skill code-to-video-cpp - cài skill, tạo skill quy tắc chủ đề, viết brief, chọn phong cách, duyệt bản thử, render, giao và làm thành loạt. Dùng khi người dùng muốn bắt đầu dự án video mới, làm video đầu tiên cho một chủ đề, tạo video tiếp theo trong loạt, hoặc hỏi cách dùng code-to-video-cpp.
---

# Làm video cho dự án mới

Skill này điều phối quy trình. Phần dựng hình, chuyển động và duyệt phim theo `code-to-video-cpp`; quy tắc nội dung theo skill chủ đề (`video-<slug>`). Thư mục skill này gọi là `$SKILL` (thư mục chứa file này).

Bắt đầu ở bước người dùng yêu cầu. Hai điểm dừng bắt buộc để người dùng quyết định: **chọn phong cách** (bước 3) và **duyệt bản thử** (bước 4). Không render bản đầy đủ khi chưa được đồng ý.

**Chạy trên máy của người dùng, không dùng đám mây.** Đọc `$SKILL/may-cuc-bo.md` trước khi dựng: kiểm tra máy, render chạy nền, tạo giọng bằng VoiceStudio.

## 1. Cài skill code-to-video-cpp vào dự án

Bỏ qua nếu `.claude/skills/code-to-video-cpp/SKILL.md` đã có.
```bash
bash $SKILL/scripts/install_skill.sh <thư-mục-dự-án>
```
Script chép skill (từ repo hiện tại nếu có, không thì tải từ github.com/petergpt/cpp-3d-styles), giữ `LICENSE` MIT, thêm `*.mp4` vào `.gitignore` và chạy thử `styles.py`. Muốn cài cả skill `lam-video` sang dự án mới thì thêm `--with-workflow`.

## 2. Skill quy tắc chủ đề

Mỗi chủ đề (kênh, loạt video) có một skill `video-<slug>`. Nếu chưa có:
```bash
bash $SKILL/scripts/new_topic.sh <slug> "<Tên chủ đề>"
```
Rồi điền cùng người dùng các mục trong `.claude/skills/video-<slug>/SKILL.md`: phong cách và bộ hình dùng chung, quy tắc nội dung, giọng điệu, đầu ra. Chủ đề y tế, tài chính, pháp luật: bắt buộc kiểm chứng nguồn, có `nguon.md` và lời miễn trừ. Xem `.claude/skills/video-ung-thu-mau/SKILL.md` làm ví dụ nếu có.

## 3. Brief và chọn phong cách — DỪNG

Thu thập brief theo `$SKILL/templates/brief.md` (chủ đề, thời lượng, khung, người xem, thông điệp, kịch bản, chữ, âm thanh). Thiếu gì thì hỏi gọn một lần; mặc định: dọc 9:16, 720×1280, 24 fps, 30–45 s, chữ tiếng Việt, không lồng tiếng.

Tìm phong cách từ thư mục `.claude/skills/code-to-video-cpp`:
```bash
python3 scripts/styles.py find "<chất liệu, ánh sáng, chuyển động>"   # không đưa cốt truyện vào truy vấn
python3 scripts/styles.py show <số>
python3 scripts/styles.py code <số>
python3 scripts/styles.py extract <số> <thư-mục-scratch>/study-<số>
```
Đưa tối đa 3 phong cách, mỗi cái một câu về cảm giác nó tạo ra, đề xuất 1, kèm kịch bản theo mốc thời gian (bảng: giây · chữ · hình). **Dừng chờ người dùng chọn.** Người dùng có thể dán recipe từ https://cpp-3d-styles.petergostev.chatgpt.site/.

## 4. Dựng cảnh và bản thử — DỪNG

```bash
bash $SKILL/scripts/new_video.sh <tên-video> [--from videos/<video-cũ>] [--frames N]
```
Tạo `videos/<tên-video>/` từ mẫu: `shot.cpp`, `sound.py`, `timeline.json`, `build.sh`, `README.md`. Mẫu chạy được ngay (một quả cầu phát sáng) để kiểm tra đường ống trước khi viết cảnh thật.

- Viết cảnh trong `shot.cpp`: học kỹ thuật từ bản extract của phong cách đã chọn, áp vào chủ đề mới, không chép cảnh gốc. Mọi mốc thời gian để thành hằng số đầu file; `sound.py` và `timeline.json` dùng cùng mốc.
- Không dựng người bằng code (skill gốc cảnh báo khó tự nhiên); dùng đồ vật, con vật, hình trừu tượng.
- Bản thử: `bash build.sh --preview 60,300,600` cho ảnh PNG cỡ nhỏ ở các khung chọn (đầu, đoạn khó nhất, cuối). Xem ảnh, tự sửa lỗi rõ ràng, rồi gửi người dùng. **Dừng chờ duyệt.**

## 5. Render bản đầy đủ

```bash
JOBS=$(( $(nproc) - 2 )) bash build.sh    # chạy nền (run_in_background); ra videos/<tên-video>/<tên-video>.mp4
```
Render song song theo số nhân CPU; mỗi tiến trình tự chạy lại dòng thời gian từ đầu nên các đoạn nối khớp nhau. Chữ lấy từ `timeline.json` (mỗi dòng tối đa khoảng 25 ký tự ở khung 720 px; `expansion=none` đã xử lý ký tự `%`).

Sau khi render: trích 5–7 khung hình, kiểm tra chữ tràn, chữ đè lên chủ thể, khung trống; `ffprobe` thời lượng; `volumedetect` mức âm (đỉnh khoảng -2 dB).

## 6. Giao và báo cáo

- Gửi MP4 cho người dùng; commit mã nguồn (không commit MP4).
- Với nội dung thông tin: `nguon.md` liệt kê nguồn cho từng câu theo mốc thời gian.
- Báo thẳng phần chưa duyệt: thường là chưa xem chuyển động liền mạch, chưa nghe âm thanh, chưa có chuyên gia duyệt nội dung. Skill gốc yêu cầu một người duyệt độc lập xem và nghe toàn bộ video; nếu không có, nói rõ và đề nghị người dùng tự xem các điểm nối.

## 7. Sửa

| Yêu cầu | Sửa ở đâu |
|---|---|
| Câu chữ, thời điểm chữ | `timeline.json` → `bash build.sh` |
| Nhịp cảnh | hằng số đầu `shot.cpp`, cùng mốc trong `sound.py` và `timeline.json` |
| Màu, chất liệu | `Ink(0x......)` và shader trong `shot.cpp` |
| Âm thanh | danh sách `CUES` và nhạc nền trong `sound.py` |

Đổi một nguyên nhân mỗi lần, render lại đoạn đó bằng `--preview`, giữ bản tốt trước đó.

## 8. Làm thành loạt

```bash
bash $SKILL/scripts/new_video.sh video-02 --from videos/video-01
```
Giữ bộ hình, màu, âm thanh dùng chung; chỉ đổi kịch bản. Cập nhật skill chủ đề khi có quy tắc mới rút ra từ góp ý của người dùng.
