---
name: video-{{SLUG}}
description: Quy tắc nội dung và hình ảnh cho loạt video về {{NAME}}. Dùng cùng lam-video và code-to-video-cpp mỗi khi làm video, kịch bản hoặc hình minh họa về {{NAME}}.
---

# Video {{NAME}}

## Người xem và giọng điệu
- Người xem: (điền)
- Giọng điệu: (ví dụ: bình tĩnh, gần gũi, không giật gân)

## Phong cách hình ảnh
- Phong cách đã chọn: #… (tìm bằng `python3 scripts/styles.py find` trong `.claude/skills/code-to-video-cpp`)
- Bộ hình dùng chung cho cả loạt: (đồ vật, con vật, hình trừu tượng; không dựng người bằng code)
- Bảng màu: (mã màu chính)
- Khung mặc định: dọc 9:16, 720×1280, 24 fps

## Quy tắc nội dung
1. Kiểm chứng: (nguồn được chấp nhận; với y tế, tài chính, pháp luật thì bắt buộc có `nguon.md`)
2. Ghi chú trên màn hình: (ví dụ "Hình minh họa", lời miễn trừ)
3. Không được: (những điều tránh nói hoặc hứa hẹn)

## Đầu ra mỗi video
- `videos/<tên>/`: MP4, `shot.cpp`, `sound.py`, `timeline.json`, `build.sh`, `README.md`
- `nguon.md` nếu là nội dung thông tin
- Báo rõ phần chưa duyệt

## Ghi nhớ từ góp ý
- (thêm dần sau mỗi video: điều người dùng thích, điều cần tránh)
