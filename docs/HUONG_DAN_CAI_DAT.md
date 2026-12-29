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

## Bước 3. Chuyển `Lossless.dll` thành `lsfg4.ngp`

PS5 không đọc được tệp `.dll` của Windows. Trang tạo gói lấy 32 shader tạo khung hình trong `Lossless.dll`, dịch sang mã của
PS5 rồi đóng thành một tệp nhỏ là `lsfg4.ngp`:

```
Lossless.dll (máy tính)  →  trang tạo gói  →  lsfg4.ngp  →  FTP  →  /data/ps5-fg-ng/ (PS5)
```

**3.1. Mở trang.** Vào [trang tạo gói](https://swordpdf.github.io/ps5-fgng/builder/) bằng Chrome hoặc Edge trên máy tính,
chờ đến khi thấy dòng **Ready. Choose your Lossless.dll.** Tệp được xử lý ngay trong trình duyệt, không gửi đi đâu.

**3.2. Chọn Output resolution.** Chọn đúng độ phân giải PS5 đang xuất ra màn hình. Xem trên PS5: Settings > Screen and
Video > Video Output > Resolution. Mỗi gói chỉ chạy ở đúng độ phân giải của nó. Gói 1440p và 1080p chưa ai chạy thử trên máy thật.

**3.3. Kéo Flow scale.** Số càng cao thì bắt chuyển động càng chính xác, nhưng càng tốn bộ nhớ và GPU.

| Mức | Bộ nhớ (ở 4K) | Nên dùng khi |
| --- | --- | --- |
| **25 %** | khoảng 26 MB | PS5 thường, PS5 Slim |
| **33 %** | khoảng 34 MB | PS5 Pro khi muốn nhẹ hơn, hoặc Slim khi muốn thử nét chuyển động hơn |
| **50 %** | khoảng 62 MB | PS5 Pro |

Đừng kéo vào vùng gạch sọc: chưa máy nào chạy thử mức đó.

<img src="readme/hd-1-chon.webp" alt="Bước 1 của trang tạo gói: chọn 4K, Flow scale 25 %, rồi thả Lossless.dll vào khung" width="620">

**3.4. Đưa `Lossless.dll` vào.** Kéo tệp từ thư mục ở bước 2 thả vào khung **Drop Lossless.dll here**. Không kéo được thì bấm
vào khung, dán đường dẫn thư mục đó vào ô địa chỉ rồi chọn tệp.

**3.5. Chờ khoảng 10 giây.** Trang chạy lần lượt ba việc, xong việc nào thì ô đó sáng xanh:

1. **Check the DLL**: kiểm tra đúng bản Lossless Scaling chưa.
2. **Translate and compile 32 shaders**: dịch từng shader, 32 ô nhỏ sáng dần.
3. **Write and check the pack**: đóng gói và so với bản chuẩn.

Xong thì hiện **Done. Your pack is ready.**

<img src="readme/hd-2-xong.webp" alt="Trang báo Done. Your pack is ready, cả 32 ô đã sáng" width="620">

**3.6. Tải về.** Phải có dòng **the checked pack, byte for byte** màu xanh, rồi bấm **Download lsfg4.ngp**.

<img src="readme/hd-3-luu.webp" alt="Khung Save it với nút Download lsfg4.ngp" width="620">

Tên tệp phải đúng là `lsfg4.ngp`. Nếu trình duyệt lưu thành `lsfg4 (1).ngp`, hãy đổi lại.

**3.7. Kiểm tra tệp (nên làm).** Bấm chuột phải vào tệp > Properties, so dòng **Size** với bảng này. Gói 4K phải đúng từng byte:

| Gói 4K | Kích thước | SHA-256 bắt đầu bằng |
| --- | --- | --- |
| 25 % | 429.580 byte | `fc3bd9491dc22151` |
| 33 % | 429.580 byte | `2208c528f2a3ac5a` |
| 50 % | 434.172 byte | `7c1cb46ecbb12c69` |

Gói 25 % và 33 % dài bằng nhau, chỉ SHA-256 phân biệt được. Cách xem: mở PowerShell trong thư mục chứa tệp, chạy `Get-FileHash .\lsfg4.ngp`.

**Muốn đổi mức khác?** Trang vẫn đang mở thì chỉ cần kéo Flow scale rồi tải lại, không phải thả `Lossless.dll` lần nữa. Các gói
đều trùng tên, nên để mỗi mức trong một thư mục riêng, ví dụ `4K-25\lsfg4.ngp` và `4K-33\lsfg4.ngp`.

**Trang báo lỗi:**

| Dòng báo | Nghĩa là |
| --- | --- |
| `This is not a Windows DLL` | Chọn nhầm tệp, hoặc tệp tải về bị hỏng. |
| `This file has none of the frame generation shaders` | Đây không phải `Lossless.dll` có LSFG 4.0. |
| `This Lossless.dll is not the build the builder was made for` | Sai phiên bản. Cần 3.3.0.0, cập nhật Lossless Scaling trong Steam. |
| `a part of the page did not load` | Mạng chập chờn. Tải lại trang bằng Ctrl + F5. |
| `The pack came out DIFFERENT` | Gói không khớp bản chuẩn. Đừng dùng, tải lại trang và làm lại. |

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
5. So kích thước tệp trên PS5 với tệp trên máy tính. Hai số phải bằng nhau; lệch là chép hỏng, hãy chép lại.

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

Bấm tạm dừng > **Settings** > **FGNG Settings**. Để **Preset = Auto** trước, rồi chỉ đổi các mục trong bảng của máy bạn. Mục
không có trong bảng thì để nguyên.

### PS5 Slim và PS5 thường

| Mục | Khuyên dùng | Nét hơn | TV 120 Hz có VRR |
| --- | --- | --- | --- |
| Flow scale của gói | 25 % | 25 % | 25 % |
| Frame Rates | **30 to 60** | 30 to 60 | 40 to 120 |
| Generator | **MOTION** | MOTION | MOTION |
| Launch Render Size | **1080p** | 1188p, ổn thì lên 1260p | 1080p |
| Đã chạy thử | **Có**, trên Slim: giữ 30 → 60, không khựng | Chưa thử đúng mức này | Tác giả gốc đã thử, với gói 50 % |

Đừng để **As shipped** với bản LSFG 4 trên các máy này: tác giả gốc đo ở 1440p với gói 50 %, game chỉ còn 24 đến 26 FPS.

### PS5 Pro

| Mục | TV 120 Hz | TV 60 Hz | Nhẹ máy nhất |
| --- | --- | --- | --- |
| Flow scale của gói | 50 %, tụt FPS thì 33 % | 50 % | không dùng gói |
| Frame Rates | **40 to 120** | 30 to 60 | 40 to 120 |
| Generator | **MOTION** | MOTION | FSR3 |
| Upscaler (PS5 Pro) | **Auto**, tự là PSSR 35 % | Auto, tự là PSSR của game | Auto |
| Graphics (PS5 Pro) | **Auto**, tự là mức PS5 | Auto, tự là mức PS5 Pro | Auto |
| Launch Render Size | **As shipped** | As shipped | As shipped |
| Đã chạy thử | Tác giả gốc: hơn một giờ, game đạt 34 đến 38 FPS nên TV nên có VRR | Tác giả gốc, bật HDR: thỉnh thoảng giật, menu vỡ hình | Chưa thử đúng bộ này |

Bản psvh1 chưa chạy thử trên PS5 Pro, nên bảng này dựa trên số đo của tác giả gốc và các preset có sẵn. Bạn nào chạy rồi
thì báo kết quả giúp nhé.

### Không dùng LSFG 4

Hai bản có danh sách cài đặt giống hệt nhau, nên các bảng trên vẫn dùng được, trừ dòng Flow scale. **Generator = MOTION** lúc
này là MOTION của FGNG. Có hai điểm khác:

- **Launch Render Size** trên Slim và PS5 thường: thử **As shipped** trước cho nét. Số R không giữ được 30 thì hạ xuống 1260p,
  1188p, 1116p rồi 1080p.
- **UI Masks = On** có tác dụng, chữ và bản đồ nhỏ trên màn hình nét hơn khi dùng LSFG 4.

File `settings.txt` của người dùng LSFG 4 cũng chép sang được. Gửi nhầm bản `lsfg4` mà chưa có gói thì FGNG tự chạy MOTION.

### Các mục khác, cho cả hai máy

| Mục | Nên để | Ghi chú |
| --- | --- | --- |
| UI Masks | On | Giữ chữ trên màn hình nét khi dùng MOTION và FSR3 thường. LSFG 4 không dùng mục này. |
| HDR Output | Found by itself | Menu vỡ hình thì tắt HDR trong cài đặt của PS5. |
| Sharpening | 0 | Thích nét hơn thì thử 40. |
| Anti-Lag | Off, bật nếu thấy trễ tay cầm | Giảm khoảng 11 ms trên PS5 thường, đo với FSR3. |
| Frame Queue | 2 | Để 1 thì ít trễ hơn nhưng dễ lặp hình. |
| FPS Counter | Frame rates lúc chỉnh, xong thì Off | R là khung hình của game, T là khung hình lên màn hình. |

**Cách tự dò mức hợp máy:** bật FPS Counter, lái xe trong thành phố vài phút. Số **R** phải giữ sát 30 (hoặc 40 với 40 to 120).
Giữ được thì tăng Launch Render Size một mức. Tụt thì hạ một mức, hoặc dùng gói có Flow scale thấp hơn.

- Với bản LSFG 4, để **Generator = MOTION** thì LSFG 4 mới chạy. FSR3 vẫn là FSR3.
- Không có mục nào tên "LSFG" hay "Lossless". Bản LSFG 4 thay chỗ MOTION, nên cứ chọn **MOTION**.
- Dòng có chữ **Next start** chỉ có tác dụng sau khi đóng và mở lại game.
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
