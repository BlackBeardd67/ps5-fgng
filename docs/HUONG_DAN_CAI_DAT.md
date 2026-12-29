# Hướng dẫn cài FGNG và LSFG 4 cho GTA VI trên PS5

Dành cho bản **FGNG 1.0.0-psvh1** của PSVIETHOA. Làm lần đầu mất khoảng 10 phút.

## Bạn dùng máy nào?

Tìm cột của máy mình và làm theo. Đây là các mức dùng với bản LSFG 4.

| | PS5 thường, PS5 Slim | PS5 Pro |
| --- | --- | --- |
| **Flow scale** khi tạo gói | **25 %** | **50 %** |
| **Frame Rates** | 30 to 60 | 30 to 60 |
| **Generator** | MOTION | MOTION |
| **Launch Render Size** | 1080p | As shipped |
| **Upscaler (PS5 Pro)** | bỏ qua | PSSR 50 % |
| **Graphics (PS5 Pro)** | bỏ qua | PS5 Pro |
| **Sharpening** | 0 | 40 |
| Đã chạy thử | PS5 Slim, khoảng 7 phút, không khựng | PS5 Pro, khoảng 3 phút, không khựng |

Cả hai máy đều thử ở đầu ra 4K, bật HDR, game 01.003.001.

**Không có Lossless Scaling?** Vẫn dùng được. Tải bản thường, bỏ qua bước 2 và 3.

## Bước 1. Chuẩn bị

- PS5 đã jailbreak, có trình nạp payload ở cổng **9021**, và **ShadowMount+** đang chạy.
- GTA VI bản **01.002.001** hoặc **01.003.001**. Bản gốc hay Việt hoá đều được.
- Tải **một** trong hai tệp ở [trang phát hành](https://github.com/thanhsondev/ps5-fgng/releases/latest):
  - `ps5-fg-ng-1.0.0-psvh1-lsfg4.elf`: bản LSFG 4, cần Lossless Scaling.
  - `ps5-fg-ng-1.0.0-psvh1.elf`: bản thường.
- Địa chỉ IP của PS5: Settings > Network > Connection Status > View Connection Status.

## Bước 2. Tạo tệp `lsfg4.ngp` trên máy tính

PS5 không đọc được `Lossless.dll`. Bạn phải đổi nó thành `lsfg4.ngp`, và chỉ chép `lsfg4.ngp` vào PS5.

**1. Tìm `Lossless.dll`.** Trong Steam, bấm chuột phải vào **Lossless Scaling** > **Manage** > **Browse local files**. Bấm chuột
phải vào `Lossless.dll` > **Properties** > **Details**: dòng **File version** phải là **3.3.0.0**.

**2. Mở [trang tạo gói](https://swordpdf.github.io/ps5-fgng/builder/)** bằng Chrome hoặc Edge. Tệp được xử lý ngay trong trình
duyệt, không gửi đi đâu.

**3. Chọn độ phân giải** PS5 đang xuất ra màn hình. TV 4K thì chọn **4K**. Chọn sai thì gói không chạy.

**4. Kéo Flow scale theo máy.** Trang để sẵn 50 %, nên dùng PS5 thường hoặc Slim thì nhớ kéo về 25 %. Đừng kéo vào vùng gạch
sọc, chưa máy nào chạy thử mức đó.

<img src="readme/hd-4-flow.webp" alt="PS5 thường và PS5 Slim kéo Flow scale về 25 %. PS5 Pro để 50 %" width="620">

**5. Thả `Lossless.dll` vào khung** "Drop Lossless.dll here" và chờ khoảng 10 giây, đến khi hiện **Done. Your pack is ready.**

<img src="readme/hd-2-xong.webp" alt="Trang báo Done. Your pack is ready, cả 32 ô đã sáng" width="520">

**6. Bấm Download lsfg4.ngp.** Tên tệp phải đúng là `lsfg4.ngp`. Bị lưu thành `lsfg4 (1).ngp` thì đổi lại.

<img src="readme/hd-3-luu.webp" alt="Khung Save it với nút Download lsfg4.ngp" width="520">

## Bước 3. Chép `lsfg4.ngp` vào PS5

1. **Đóng hẳn game.**
2. Mở FileZilla, nhập IP của PS5 vào ô Host và `2121` vào ô Port, rồi kết nối. Tên và mật khẩu để trống.
3. Vào thư mục `/data/ps5-fg-ng`. Chưa có thì tạo mới.
4. Kéo `lsfg4.ngp` vào đó. Kết quả phải là `/data/ps5-fg-ng/lsfg4.ngp`.

Trang cài đặt FGNG ở cổng 8111 không có chỗ tải tệp lên, phải dùng FTP.

## Bước 4. Chạy FGNG

1. Kiểm tra game đã đóng và ShadowMount+ đang chạy.
2. Gửi tệp `.elf` lên IP của PS5, cổng **9021**.
3. Chờ thông báo có chữ **Fixed by PSVIETHOA**, rồi mở game.

Khởi động lại PS5 thì gửi lại tệp `.elf`. Muốn tự động, cho nó vào autoload của trình quản lý payload, xếp sau ShadowMount+.
`lsfg4.ngp` chỉ cần chép một lần.

## Bước 5. Chỉnh trong game

1. Bấm tạm dừng > **Settings** > **FGNG Settings**.
2. Để **Preset = Auto**, rồi chỉnh các mục theo bảng ở đầu trang.
3. **Đóng và mở lại game.** Frame Rates, Launch Render Size, Upscaler và Graphics chỉ có tác dụng từ lần mở sau.

Không có mục nào tên "LSFG". Bản LSFG 4 chạy thay chỗ **MOTION**, nên cứ chọn MOTION.

Trên TV, bật **Game Mode** và tắt tính năng làm mượt chuyển động (MEMC, Motion Smoothing).

## Bước 6. Kiểm tra

Bật **FPS Counter** trong FGNG Settings: **R** là khung hình của game, **T** là khung hình lên màn hình. Đúng thì R khoảng 30 và
T khoảng 60. Mới vào game phải chờ khoảng nửa phút.

Muốn chắc LSFG 4 đang chạy, dùng FTP mở `/data/ps5-fg-ng/status.txt`, tìm dòng `lsfg4=`. Ghi `state 3` là đang chạy.

## Gặp lỗi

| Hiện tượng | Cách xử lý |
| --- | --- |
| Gửi `.elf` xong không hiện gì | Kiểm tra IP, cổng 9021 và jailbreak, rồi gửi lại. |
| Báo game đang chạy sẵn | Đóng hẳn game rồi mở lại, không cần gửi lại `.elf`. |
| Vào game không có FGNG Settings | Kiểm tra ShadowMount+, đóng hẳn game rồi mở lại. |
| R tụt dưới 30, hình khựng | PS5 thường, Slim: hạ Launch Render Size xuống 1080p; đã 1080p thì đổi Generator sang FSR3. PS5 Pro: dùng gói 33 %, hoặc Upscaler PSSR 35 %. |
| Trang tạo gói không nhận `Lossless.dll` | Sai phiên bản. Cập nhật Lossless Scaling trong Steam lên 3.3.0.0. |
| `lsfg4=` ghi `why 1` | Không thấy tệp. Kiểm tra lại tên và thư mục ở bước 3. |
| `why 4`, `why 5` | Tệp hỏng. Tải và chép lại. |
| `why 6` | Gói khác độ phân giải PS5 đang xuất. Tạo lại gói. |
| `why 9` | Thiếu bộ nhớ. Tạo gói có Flow scale thấp hơn. |
| Menu vỡ hình | Tắt HDR trên PS5. |
| Chữ, bản đồ nhỏ bị nhoè khi xoay camera | LSFG 4 không tách riêng giao diện game. Đổi Generator sang FSR3 để so. |

Khi `lsfg4=` báo lỗi, game vẫn chạy và FGNG dùng MOTION thường thay thế. Vẫn không được thì gửi kèm
`/data/ps5-fg-ng/report.zip` khi hỏi. Trong đó không có tên tài khoản hay địa chỉ IP.

## Câu hỏi thường gặp

**Flow scale để 50 % luôn được không?** PS5 Pro thì được. PS5 thường và Slim nên để 25 %.

**Đổi mức Flow scale thế nào?** Trên trang tạo gói, kéo mức mới rồi tải lại. Đóng game, chép đè `lsfg4.ngp`, mở lại game.

**TV 120 Hz thì sao không để 40 to 120?** Chế độ này cần game giữ được 40 FPS. Trên PS5 Pro với PSSR 50 % và đồ hoạ PS5 Pro, game chỉ
đạt trung bình khoảng 34 FPS nên hình không đều. Muốn thử thì để Upscaler và Graphics là Auto, và nên có TV hỗ trợ VRR.

**Muốn nét hơn trên PS5 thường, Slim?** Tăng Launch Render Size lên 1116p, 1188p, 1260p, mỗi lần một mức, miễn là R vẫn giữ khoảng
30. Đừng để As shipped với bản LSFG 4: tác giả gốc đo game chỉ còn 24 đến 26 FPS ở 1440p.

**Không dùng LSFG 4 thì chỉnh gì?** Vẫn theo bảng trên, bỏ qua Flow scale. PS5 thường và Slim có thể thử Launch Render Size =
As shipped trước, tụt FPS thì hạ dần. Bù lại, chữ trên màn hình nét hơn so với LSFG 4.

**Chia sẻ file cài đặt được không?** Được. Chép `/data/ps5-fg-ng/settings.txt` cho người dùng **cùng loại máy**. Đừng gửi `web.txt` và
`web-key.txt`, vì trong đó có mã đổi cài đặt.

**Chỉnh bằng điện thoại thế nào?** Bấm tạm dừng, quét mã QR ở góc dưới bên phải TV. Trang báo **Read only** thì nhập mã 6 số nằm dưới
mã QR.

**Gỡ thế nào?** Chỉ bỏ LSFG 4: xoá `/data/ps5-fg-ng/lsfg4.ngp`. Bỏ hẳn: bỏ `.elf` khỏi autoload, khởi động lại PS5, rồi xoá thư mục
`/data/ps5-fg-ng`. FGNG không sửa tệp game nào trên ổ đĩa.

**Cho bạn bè xin `lsfg4.ngp` được không?** Không. Lossless Scaling là phần mềm trả phí và `lsfg4.ngp` được tạo từ nó. Hãy gửi bạn bè trang
này để họ tự tạo.

<details>
<summary>Kiểm tra gói 4K có đúng từng byte không</summary>

Mở PowerShell trong thư mục chứa tệp, chạy `Get-FileHash .\lsfg4.ngp`, rồi so với bảng:

| Gói 4K | Kích thước | SHA-256 bắt đầu bằng |
| --- | --- | --- |
| 25 % | 429.580 byte | `fc3bd9491dc22151` |
| 33 % | 429.580 byte | `2208c528f2a3ac5a` |
| 50 % | 434.172 byte | `7c1cb46ecbb12c69` |

</details>
