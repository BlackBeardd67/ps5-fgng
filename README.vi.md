<p align="center">
  <img src="docs/readme/banner.png" alt="FGNG, FrameGen NextGeneration, PSVIETHOA vá: 30 lên 60, 40 lên 120 và 60 lên 120 khung hình mỗi giây" width="100%">
</p>

<p align="center"><a href="README.md">English</a> · <b>Tiếng Việt</b></p>

<p align="center">
  <a href="https://github.com/thanhsondev/ps5-fgng/releases/latest"><img src="https://img.shields.io/github/v/release/thanhsondev/ps5-fgng?style=flat-square&color=f26654&label=release" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-GPL--3.0-3a3a40?style=flat-square" alt="License: GPL-3.0"></a>
  <img src="https://img.shields.io/badge/firmware-up%20to%2014.42-3a3a40?style=flat-square" alt="Firmware up to 14.42">
  <img src="https://img.shields.io/badge/game-01.002.001%20%C2%B7%2001.003.001-3a3a40?style=flat-square" alt="Game 01.002.001 and 01.003.001">
</p>

<p align="center">
  <b>Tạo thêm khung hình cho GTA VI trên PS5 và PS5 Pro đã jailbreak.</b><br>
  30 → 60 trên màn hình 60 Hz, 40 → 120 hoặc 60 → 120 trên màn hình 120 Hz. Chỉnh ngay trong menu game hoặc trên điện thoại.
</p>

<p align="center">
  <a href="https://github.com/thanhsondev/ps5-fgng/releases/latest"><b>Tải về</b></a> ·
  <a href="docs/HUONG_DAN_CAI_DAT.md"><b>Hướng dẫn có ảnh</b></a> ·
  <a href="#lossless-scaling-lsfg-40"><b>LSFG 4.0</b></a> ·
  <a href="docs/REFERENCE.md"><b>Tài liệu gốc</b></a>
</p>

> [!NOTE]
> **Đây là bản do [PSVIETHOA](https://psviethoa.com) vá.** Bản này chạy được firmware 14.42, cả game 01.002.001 lẫn
> 01.003.001, và cả bản Việt hoá. FGNG gốc do bsk193 và Sword viết:
> [Swordpdf/ps5-fgng](https://github.com/Swordpdf/ps5-fgng). Đã sửa những gì: [docs/PSVIETHOA.md](docs/PSVIETHOA.md#tiếng-việt).

## Giao diện cài đặt

<p align="center"><img src="docs/readme/settings.png" alt="Trang cài đặt trên máy tính và điện thoại: khung xem tốc độ khung hình đang chạy 30 lên 60, danh sách mục bên trái, ô tìm kiếm và các mục Preset, Frame Generation, Frame Rates" width="100%"></p>

- **Trong game:** bấm tạm dừng, vào Settings > **FGNG Settings**. Mục **FGNG Graphics** bên cạnh là trang đồ hoạ ẩn của game.
- **Trên điện thoại hoặc máy tính:** quét mã QR hiện trong menu game. Trang này cho xem tốc độ khung hình trực tiếp, có đủ
  mọi cài đặt và ô tìm kiếm.
- **Còn có:** bộ đếm FPS và biểu đồ khung hình, PSSR 35 % hoặc 50 % trên PS5 Pro, tắt nhoè chuyển động, tối viền, loá ống
  kính, chỉnh góc nhìn, và nạp bản vá XML của riêng bạn.
- Trang báo **Read only** là đang khoá. Nhập mã 6 số nằm dưới mã QR trên TV để mở.

## Cách hoạt động

<p align="center"><img src="docs/readme/how-it-works.vi.png" alt="Ba chế độ trên cùng một trục thời gian. 30 lên 60: thêm một khung hình giữa hai khung hình của game. 40 lên 120: thêm hai. 60 lên 120: thêm một. Các khung hình cách đều nhau" width="100%"></p>

1. **Đọc** từng khung hình game vừa dựng xong, kèm dữ liệu chuyển động và chiều sâu (MOTION), hoặc tự dò chuyển động
   trong ảnh (FSR 3.1, LSFG 4.0).
2. **Dựng** thêm một hoặc hai khung hình ở giữa bằng GPU của PS5. Với MOTION và FSR3, chữ và biểu tượng trên màn hình được
   lấy từ khung hình thật nên đỡ nhoè.
3. **Chia nhịp** để các khung hình lên màn hình cách đều nhau. Màn hình có VRR thì chạy theo nhịp của game.

## Tải về

| Tệp | Dùng để |
|---|---|
| [**ps5-fg-ng-1.0.0-psvh1.elf**](https://github.com/thanhsondev/ps5-fgng/releases/download/v1.0.0-psvh1/ps5-fg-ng-1.0.0-psvh1.elf) | **Bản thường**, có MOTION và FSR3 |
| [**ps5-fg-ng-1.0.0-psvh1-lsfg4.elf**](https://github.com/thanhsondev/ps5-fgng/releases/download/v1.0.0-psvh1/ps5-fg-ng-1.0.0-psvh1-lsfg4.elf) | Bản LSFG 4.0, chạy thay chỗ MOTION. Cần [gói bạn tự tạo](#lossless-scaling-lsfg-40) |

Chỉ gửi một trong hai tệp. [Trang phát hành](https://github.com/thanhsondev/ps5-fgng/releases/latest) có mã kiểm tra tệp và ghi rõ đã chạy thử trên máy nào.

## Cài đặt nhanh

Bạn cần PS5 hoặc PS5 Pro đã jailbreak, có trình nạp payload ở cổng 9021, **ShadowMount+** đang chạy, và game bản 01.002.001
(PPSA38500) hoặc 01.003.001 (PPSA01547, PPSA38500).

1. Đóng game, gửi tệp `.elf` lên cổng 9021. Muốn tự động thì cho vào autoload của trình quản lý payload, xếp sau ShadowMount+.
2. Chờ thông báo có chữ **Fixed by PSVIETHOA**, rồi mở game.
3. Bấm tạm dừng, vào Settings > **FGNG Settings**. Preset **Auto** tự chọn tốc độ hợp với máy và màn hình.

Khởi động lại PS5 thì gửi lại tệp. **Cập nhật**, kể cả từ bản FGNG gốc: đóng game rồi gửi tệp mới, cài đặt vẫn giữ nguyên.
**Đang dùng ps5-mvfg:** bỏ nó khỏi autoload và khởi động lại máy trước.

PS5 thường và Slim nên bắt đầu với **30 to 60** và **Launch Render Size 1080p**. PS5 Pro muốn 4K 60 FPS thì để **30 to 60**,
**PSSR 50 %** và **Graphics PS5 Pro**. Bảng đầy đủ: [Bạn dùng máy nào?](docs/HUONG_DAN_CAI_DAT.md#bạn-dùng-máy-nào)

## Lossless Scaling (LSFG 4.0)

FGNG không kèm thứ gì của Lossless Scaling. Bạn tự tạo một tệp `lsfg4.ngp` từ bản mình đã mua. `Lossless.dll` không chép
vào PS5.

1. Mở [trang tạo gói](https://swordpdf.github.io/ps5-fgng/builder/) trên máy tính. Trang chạy trong trình duyệt, không tải tệp của bạn lên đâu.
2. Chọn độ phân giải PS5 đang xuất ra màn hình và mức **Flow scale**. PS5 thường và Slim kéo về
   25 %, PS5 Pro để 50 %.
3. Thả `Lossless.dll` bản 3.3.0.0 vào (Steam: Manage > Browse local files), rồi tải `lsfg4.ngp` về.
4. Đóng game, dùng FTP chép tệp vào `/data/ps5-fg-ng/lsfg4.ngp`.
5. Gửi tệp `.elf` có đuôi **lsfg4** và để **Generator** là **MOTION**. LSFG 4.0 chạy thay chỗ đó.

Tệp `status.txt` trong cùng thư mục ghi `lsfg4=state 3` là đang chạy. LSFG 4.0 không tách riêng giao diện game nên chữ trên
màn hình có thể nhoè, và khá nặng GPU; thấy khó chịu thì chuyển sang FSR3. Số đo của tác giả gốc:
[docs/LSFG4.md](docs/LSFG4.md). Đừng chia sẻ `Lossless.dll` và gói này.

Từng bước có ảnh và bảng sửa lỗi: **[docs/HUONG_DAN_CAI_DAT.md](docs/HUONG_DAN_CAI_DAT.md)**.

## Gặp lỗi

Tệp `/data/ps5-fg-ng/status.txt` ghi FGNG đã làm gì và vì sao. Khi báo lỗi, gửi kèm `report.zip` cùng thư mục; trong đó không
có tên tài khoản, địa chỉ IP hay mã máy.

Lỗi của bản này xin báo cho [PSVIETHOA](https://psviethoa.com), đừng báo cho tác giả gốc.

## Ghi công và giấy phép

FGNG do [bsk193](https://github.com/bsk193) và [Sword](https://github.com/Swordpdf) viết, kế thừa ps5-mvfg và những người
đóng góp cho dự án đó. Hồ sơ game 01.003.001 là của jamesst20 ([PR #281](https://github.com/Swordpdf/ps5-fgng/pull/281)).
Bản vá: PSVIETHOA. Danh sách đầy đủ: [README tiếng Anh](README.md#credits).

Giấy phép GPL-3.0-or-later ([LICENSE](LICENSE)). Mã nguồn đầy đủ nằm trong kho này:
nhánh `main` là của bản LSFG 4.0, tag [v1.0.0-psvh1](https://github.com/thanhsondev/ps5-fgng/tree/v1.0.0-psvh1) là của bản thường.
