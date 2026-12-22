# Chạy trên máy của người dùng

Mặc định làm mọi việc trên máy, không dùng phiên đám mây. Nếu `CLAUDE_CODE_REMOTE=true` thì đang ở đám mây: báo người dùng và đề nghị mở phiên cục bộ, không render ở đây trừ khi họ yêu cầu.

## Chuẩn bị (một lần mỗi máy)
`bash .claude/skills/lam-video/scripts/kiem_tra_may.sh`. Thiếu gì thì nêu tên và hỏi trước khi cài. Trên Windows chạy bằng Git Bash; đường dẫn repo nên ngắn (ví dụ `C:\video\Trans-voice-app`), và bật `git config core.longpaths true`.

## Chạy nền
- Mọi lệnh render đầy đủ chạy bằng Bash với `run_in_background: true`, ghi log ra file; không chờ bằng `sleep`. Báo người dùng thời gian ước tính, đo từ 2–3 khung thử.
- Chừa 1–2 luồng CPU để người dùng vẫn làm việc được: `JOBS=$(( $(nproc) - 2 )) bash build.sh`.
- Máy ngủ hoặc tắt ứng dụng thì lệnh dừng. Nhắc người dùng để máy thức. `l01-nha-may-mau/build.sh` lưu từng đoạn 10 giây trong `.render/`, chạy lại là làm tiếp.

## Giọng đọc: VoiceStudio
- Chạy tại `http://127.0.0.1:3900`; đã dùng được `GET /health`, `GET /profiles`, `POST /v1/audio/transcriptions` (model `whisper-1`, `language=vi`). Lệnh tạo giọng: đọc `GET /openapi.json` hoặc dùng lại `02_voice/tao_giong.py` của dự án `ung-thu-mau-tuan-1` trên máy nếu tìm thấy. Không đoán.
- Giọng kênh ung thư máu: hồ sơ **Doctor** (id `cfbcaffb`), người dùng đã chọn và xác nhận có quyền dùng ngày 20/12/2026. Mô tả video ghi "Giọng đọc tổng hợp"; không xưng là bác sĩ.
- Tạo từng câu rồi ghép; giọng này hay có tiếng thừa ở đầu câu, phải cắt. Nghỉ khoảng 0,6 giây giữa câu, 1,3 giây giữa đoạn (mỗi đoạn cách nhau một dòng trống trong file lời).
- Kiểm tra bằng cách cho máy nghe lại (transcriptions) và so với lời gốc; tạo lại câu sai. Gửi file đầu cho người dùng nghe trước khi làm tiếp.
- Chỉ đọc hồ sơ giọng, không sửa hay xóa; không mua credit.
