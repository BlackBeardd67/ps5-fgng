# Hướng dẫn cài FGNG và LSFG 4 cho GTA VI

Dành cho bản **FGNG 1.0.0-psvh1** của PSVIETHOA. Làm lần đầu mất khoảng 10 phút.

> **`Lossless.dll` không chép vào PS5.** Bạn dùng nó trên máy tính để tạo ra tệp `lsfg4.ngp`, rồi chỉ chép `lsfg4.ngp` vào PS5.

**Có hai trang web khác nhau, đừng nhầm:**

| Trang | Dùng để | Có chỗ thả tệp không |
| --- | --- | --- |
| [Trang tạo gói](https://swordpdf.github.io/ps5-fgng/builder/) | biến `Lossless.dll` thành `lsfg4.ngp` | **Có**, khung "Drop Lossless.dll here" |
| Trang cài đặt FGNG, `http://<IP của PS5>:8111` | chỉnh cài đặt | **Không**. `lsfg4.ngp` chép vào PS5 bằng FTP (bước 4) |

**Chọn bản nào?**

| | Bản thường | Bản LSFG 4 |
| --- | --- | --- |
| Tệp | `ps5-fg-ng-1.0.0-psvh1.elf` | `ps5-fg-ng-1.0.0-psvh1-lsfg4.elf` |
| Cần Lossless Scaling | Không | Có, bản mua trên Steam |
| Các bước cần làm | 1, 5, 6 | Tất cả |

Mỗi lần chỉ gửi **một** trong hai tệp.

## Bước 1. Chuẩn bị

- PS5 hoặc PS5 Pro đã jailbreak, có trình nạp payload ở cổng **9021**.
- **ShadowMount+** đang chạy.
- GTA VI bản **01.002.001** hoặc **01.003.001**, bản gốc hay Việt hoá đều được.
- Tệp `.elf` tải ở [trang phát hành](https://github.com/thanhsondev/ps5-fgng/releases/latest).
- Địa chỉ IP của PS5: Settings > Network > Connection Status > View Connection Status. Ví dụ bên dưới dùng `192.168.1.50`, bạn thay bằng số của máy mình.

Làm bản LSFG 4 thì cần thêm máy tính Windows và một phần mềm FTP, ví dụ FileZilla.

## Bước 2. Lấy `Lossless.dll`

1. Mua và cài **Lossless Scaling** trên Steam, rồi để Steam cập nhật lên bản mới nhất.
2. Trong thư viện Steam, bấm chuột phải vào **Lossless Scaling** > **Manage** > **Browse local files**.
3. Trong thư mục vừa mở có tệp `Lossless.dll`. Để nguyên ở đó, chỉ cần nhớ chỗ.
4. Kiểm tra phiên bản: bấm chuột phải vào tệp > **Properties** > thẻ **Details**. Dòng **File version** phải là **3.3.0.0**.

## Bước 3. Tạo `lsfg4.ngp`

1. Mở [trang tạo gói](https://swordpdf.github.io/ps5-fgng/builder/) bằng Chrome hoặc Edge. Tệp được xử lý ngay trong trình duyệt, không gửi đi đâu.
2. Ở **Output resolution**, chọn đúng độ phân giải PS5 đang xuất ra màn hình. Xem trên PS5: Settings > Screen and Video > Video Output > Resolution. Chọn sai thì gói không chạy.
3. Kéo **Flow scale** theo máy của bạn:

   | Mức | Bộ nhớ (ở 4K) | Nên dùng khi |
   | --- | --- | --- |
   | **25 %** | khoảng 26 MB | PS5 thường, PS5 Slim, ưu tiên mượt |
   | **33 %** | khoảng 34 MB | muốn cân bằng |
   | **50 %** | khoảng 62 MB | PS5 Pro, ưu tiên khung hình tạo ra chính xác hơn |

   Đừng kéo vào vùng gạch sọc: chưa máy nào chạy thử mức đó.

   <img src="readme/hd-1-chon.webp" alt="Bước 1 của trang tạo gói: chọn 4K, Flow scale 25 %, rồi thả Lossless.dll vào khung" width="620">

4. Kéo `Lossless.dll` thả vào khung **Drop Lossless.dll here**, hoặc bấm vào khung để chọn tệp.
5. Chờ khoảng 10 giây đến khi hiện **Done. Your pack is ready.**

   <img src="readme/hd-2-xong.webp" alt="Trang báo Done. Your pack is ready, cả 32 ô đã sáng" width="620">

6. Bấm **Download lsfg4.ngp**. Phải có dòng **the checked pack, byte for byte** màu xanh.

   <img src="readme/hd-3-luu.webp" alt="Khung Save it với nút Download lsfg4.ngp" width="620">

Tên tệp phải đúng là `lsfg4.ngp`. Nếu trình duyệt lưu thành `lsfg4 (1).ngp`, hãy đổi lại.

## Bước 4. Chép `lsfg4.ngp` vào PS5

1. **Đóng hẳn game.**
2. Bật FTP trên PS5. Mở FileZilla, nhập:
   - Host: `192.168.1.50`
   - Port: `2121` (công cụ jailbreak của bạn có thể dùng cổng khác, xem thông báo của nó)
   - Username và Password: để trống
3. Bên phía PS5, vào thư mục `/data/ps5-fg-ng`. Chưa có thì tạo mới, đúng tên này.
4. Kéo `lsfg4.ngp` vào đó. Đường dẫn cuối cùng phải là:

   ```
   /data/ps5-fg-ng/lsfg4.ngp
   ```

Không quen dùng FileZilla thì mở Command Prompt ở thư mục chứa tệp và chạy lệnh này:

```
curl -T lsfg4.ngp "ftp://192.168.1.50:2121/data/ps5-fg-ng/lsfg4.ngp"
```

## Bước 5. Gửi tệp `.elf`

1. Kiểm tra ShadowMount+ đã chạy và game đang đóng.
2. Gửi tệp `.elf` lên IP của PS5, cổng **9021**, bằng phần mềm gửi payload bạn hay dùng.
3. Màn hình hiện **"FrameGen NextGeneration … is ready. Fixed by PSVIETHOA"** là được.
4. Mở game.

Khởi động lại PS5 thì phải gửi lại tệp `.elf`. Muốn tự động, cho tệp vào mục autoload của trình quản lý payload, xếp sau ShadowMount+. `lsfg4.ngp` chỉ cần chép một lần.

> Trang tạo gói ghi tên tệp của bản gốc là `ps5-fg-ng-1.0.0-lsfg4.elf`. Bạn gửi tệp có chữ **psvh1** thay cho tệp đó.

## Bước 6. Chỉnh trong game

Bấm tạm dừng > **Settings** > **FGNG Settings**.

| Mục | PS5 thường, Slim | PS5 Pro |
| --- | --- | --- |
| Generator | MOTION | MOTION |
| Frame Rates | 30 to 60 | 40 to 120 nếu màn hình có 120 Hz, không thì 30 to 60 |
| Launch Render Size | 1080p | As shipped |

- Với bản LSFG 4, để **Generator = MOTION** thì LSFG 4 mới chạy. FSR3 vẫn là FSR3.
- Dòng có chữ **Next start** chỉ có tác dụng sau khi đóng và mở lại game.
- Muốn nét hơn, tăng Launch Render Size lên 1116p, 1188p rồi 1260p, mỗi lần một mức.
- Không có mục nào tên "LSFG" hay "Lossless". Bản LSFG 4 thay chỗ MOTION, nên cứ chọn **MOTION**.
- Chỉnh bằng điện thoại: bấm tạm dừng, quét mã QR ở góc dưới bên phải màn hình TV. Nếu trang báo **Read only**, nhập mã 6 số hiện dưới mã QR rồi bấm **Unlock**.

## Bước 7. Kiểm tra LSFG 4 đã chạy chưa

Chơi khoảng một phút, rồi dùng FTP mở tệp `/data/ps5-fg-ng/status.txt` và tìm dòng bắt đầu bằng `lsfg4=`.

`lsfg4=state 3 (on, in MOTION's place)` là **đang chạy**. Nếu game đã đóng, xem tệp `status-prev.txt`.

Thông báo trên màn hình vẫn ghi "MOTION" vì LSFG 4 chạy ở vị trí của MOTION. Đó không phải lỗi.

## Gặp lỗi

| Hiện tượng | Cách xử lý |
| --- | --- |
| Trang tạo gói không nhận `Lossless.dll` | Tệp không phải bản 3.3.0.0. Cập nhật Lossless Scaling trong Steam rồi thử lại. |
| `lsfg4=` ghi `why 1` | Không thấy tệp lúc mở game. Kiểm tra tên và đường dẫn ở bước 4, rồi mở lại game. |
| `why 4` hoặc `why 5` | Tệp chép bị hỏng. Tải và chép lại. |
| `why 6` | Gói khác độ phân giải PS5 đang xuất. Tạo lại gói cho đúng. |
| `why 9` | Game không còn đủ bộ nhớ. Tạo gói có Flow scale thấp hơn. |
| Cả `status.txt` lẫn `status-prev.txt` không có dòng `lsfg4=` | Bạn đang chạy bản thường, hoặc chưa mở game lần nào. Gửi tệp có đuôi `lsfg4`. |
| Gửi `.elf` xong không hiện gì | Kiểm tra IP, cổng 9021 và trạng thái jailbreak, rồi gửi lại. |
| Có thông báo nhưng vào game không có FGNG | Kiểm tra ShadowMount+, đóng hẳn game rồi mở lại. |
| Mất khoảng nửa phút đầu mới mượt | Bình thường. Nếu ps5debug đang chạy, FGNG chờ thêm 25 giây. |
| Menu vỡ hình hoặc giật | Thử tắt HDR trên PS5. |
| Hình không đều ở 40 to 120 | Game tụt dưới 40 FPS trên màn hình không có VRR. Chuyển về 30 to 60. |
| Bị chồng hình ở bản đồ, chữ trên màn hình | LSFG 4 không tách riêng giao diện game. Chuyển Generator sang FSR3 nếu thấy khó chịu. |

Khi `lsfg4=` báo lỗi, game vẫn chạy và FGNG dùng MOTION thay thế.

Vẫn không được thì gửi kèm tệp `/data/ps5-fg-ng/report.zip`. Trong đó không có tên tài khoản hay địa chỉ IP.

## Gỡ bỏ

- **Chỉ bỏ LSFG 4:** xoá `/data/ps5-fg-ng/lsfg4.ngp` rồi mở lại game.
- **Bỏ hẳn FGNG:** bỏ tệp `.elf` khỏi autoload, khởi động lại PS5, rồi xoá thư mục `/data/ps5-fg-ng`. FGNG không sửa tệp game nào trên ổ đĩa.

## Đừng chia sẻ `Lossless.dll` và `lsfg4.ngp`

Lossless Scaling là phần mềm trả phí, và `lsfg4.ngp` được tạo từ nó. Đăng hai tệp này lên mạng là vi phạm bản quyền. Hãy gửi bạn bè trang hướng dẫn này để họ tự tạo từ bản của mình.
