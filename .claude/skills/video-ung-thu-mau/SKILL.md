---
name: video-ung-thu-mau
description: Quy tắc nội dung khi làm video giáo dục về ung thư máu (bệnh bạch cầu, u lympho, đa u tủy) bằng skill code-to-video-cpp. Dùng cùng code-to-video-cpp mỗi khi làm video, hình minh họa hoặc kịch bản về ung thư máu, tủy xương, tế bào máu.
---

# Video giáo dục về ung thư máu

Làm hình ảnh bằng skill `code-to-video-cpp` (chạy `python3 scripts/styles.py ...` từ thư mục `.claude/skills/code-to-video-cpp`). Skill này chỉ bổ sung quy tắc nội dung.

## Phong cách gợi ý

| Số | Phong cách | Minh họa cho |
|---|---|---|
| 46 | Sunlit cells | Tủy xương, nơi sinh ra tế bào máu |
| 59 | Interference stain | Tế bào phân chia, tế bào bất thường nhân lên |
| 427 | Dark-field suspension | Tế bào máu trôi trong dịch, "dưới kính hiển vi" |
| 261 | Màng và mao mạch đỏ | Mạch máu, tuần hoàn |
| 98 | Ripple caustics | Mở đầu / kết thúc mang tính hy vọng |

Dựng một bộ tế bào dùng chung (hồng cầu, bạch cầu, tiểu cầu, tế bào bất thường) với cùng màu, chất liệu và ánh sáng để cả loạt video đồng bộ. Không dựng người bằng code; cảnh có người dùng footage thật hoặc nguồn khác.

## Quy tắc nội dung (bắt buộc)

1. **Kiểm chứng** mọi số liệu và khẳng định y khoa với nguồn uy tín (WHO, NCI/cancer.gov, Hội Ung thư Mỹ, Bộ Y tế, bệnh viện chuyên khoa). Ghi nguồn vào file mô tả đi kèm video. Không chắc thì bỏ hoặc nói "có thể".
2. **Ghi rõ minh họa**: hiện dòng "Hình minh họa, không phải ảnh hiển vi thật" khi có cảnh tế bào.
3. **Miễn trừ** ở cuối: "Nội dung tham khảo, không thay thế chẩn đoán và tư vấn của bác sĩ."
4. **Không tư vấn điều trị cụ thể** (tên thuốc, liều, phác đồ), không hứa chữa khỏi, không quảng cáo sản phẩm hay "thuốc nam chữa ung thư".
5. **Giọng điệu**: bình tĩnh, tôn trọng người bệnh; tránh hình ảnh gây sợ hãi. Hướng thông điệp về nhận biết dấu hiệu, đi khám sớm, tuân thủ điều trị, hiến máu/tủy.
6. **Triệu chứng** chỉ nêu như dấu hiệu cần đi khám (mệt kéo dài, xanh xao, dễ bầm tím/chảy máu, sốt hoặc nhiễm trùng lặp lại, sụt cân, sưng hạch), không dùng để tự chẩn đoán.

## Đầu ra mỗi video

- MP4 (mặc định dọc 9:16, 24 fps, có âm thanh) + mã nguồn C++ có thể chỉnh sửa.
- `nguon.md`: danh sách nguồn cho từng khẳng định trong video.
- Báo rõ phần nào chưa được duyệt (xem lại chuyển động, nghe âm thanh, kiểm chứng y khoa).
