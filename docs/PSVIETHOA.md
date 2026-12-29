# FGNG 1.0.0-psvh1, fixed by PSVIETHOA

[English](#english) · [Tiếng Việt](#tiếng-việt)

A fork of [FGNG 1.0.0](https://github.com/Swordpdf/ps5-fgng) by bsk193 and Sword, GPL-3.0-or-later like the original.
Changed by PSVIETHOA in December 2026. The generators (`core/`, `gpu/`, `shaders/`) are the official release's, byte for
byte: only the loader, the game profiles and the settings page changed.

## English

### What it runs on

| | |
| --- | --- |
| Firmware | every firmware of FGNG 1.0.0, and 14.20, 14.22, 14.23, 14.40 and **14.42** |
| Game | GTA VI **01.002.001** (PPSA38500) and **01.003.001** (PPSA01547, PPSA38500), told apart by itself at each start |
| Copies | the game as shipped, and repacked or translated ones (the PSVIETHOA Vietnamese release included) with the 30 FPS limit untouched, or "60 FPS", "unlock FPS", "full refresh" or "40 FPS" in their eboot |

### What changed

- **Firmware 14.42.** Built with the current ps5-payload-dev SDK. The official file ends before its first line there,
  without a word: its SDK does not know that firmware.
- **01.003.001 for PPSA38500 and PPSA01547**: jamesst20's profiles
  ([PR #281](https://github.com/Swordpdf/ps5-fgng/pull/281)).
- **Copies whose eboot has the frame limit changed.** They were refused as an unknown copy in the modes above 30 FPS,
  and ran their added frames against a game at 60 FPS in 30 → 60. Now a mode above 30 FPS takes them as they are, and
  30 → 60 gives the game its own limit back for that start. Nothing on the disk is changed.
- **Code that cannot be read while the game runs** (some copies and firmwares): the version is told all the same, so the
  start is no longer refused as "no version NG knows", and a failed read no longer takes 01.003.001 for 01.002.001.
- **A conflict with translated copies of 01.003.001**: the Settings tab's words lay over those of the translation's own
  code. They moved.
- **Never another version's places, never another start of the game**: nothing is read from or written to the game until
  its version is known, and FGNG's core goes only into the start it prepared.
- **XML patches for 01.003.001** are read for that version before FGNG picks its own places, so the two keep clear of
  each other.
- **Slow starts**: FGNG waits 90 s for the game's screen buffers, not 30 s.
- **The settings page** is redrawn: search, a live view of the frame rate, less to scroll on a phone.

### How to use it

1. Have ShadowMount+ running (as for the official release, the game reads FGNG's file through it).
2. Close the game. Send **one** `.elf` to port 9021. A message on the screen names the version and PSVIETHOA.
3. Start the game. Pause: Settings > FGNG Settings.

Coming from the official FGNG: close the game and send this file. The settings are kept.
If something goes wrong, `/data/ps5-fg-ng/status.txt` says what FGNG did (`code=`, `why=`, `frame_limit=`), and
`report.zip` beside it is what a report needs.

### Not yet known

Everything above was checked on a PC: the upstream tests, and FGNG's own placing and writing code run against 12 eboots of
both versions, shipped and translated. The release page says what has run on a console.
On 01.003.001 the optional patches made for VI-Patch (vignette, lens flare, depth of field) do nothing yet.

### LSFG 4.0

`ps5-fg-ng-1.0.0-psvh1-lsfg4.elf` (branch `lsfg4`) is the same with LSFG 4.0 in MOTION's place. It holds nothing of
Lossless Scaling: make the pack `lsfg4.ngp` from your own `Lossless.dll` 3.3.0.0 with the page
[docs/builder](https://swordpdf.github.io/ps5-fgng/builder/) in your browser and put it on the console as
`/data/ps5-fg-ng/lsfg4.ngp`. Do not share `Lossless.dll` or the pack.

## Tiếng Việt

### Chạy được với

| | |
| --- | --- |
| Firmware | mọi firmware FGNG 1.0.0 hỗ trợ, thêm 14.20, 14.22, 14.23, 14.40 và **14.42** |
| Game | GTA VI **01.002.001** (PPSA38500) và **01.003.001** (PPSA01547, PPSA38500), tự nhận phiên bản mỗi lần mở game |
| Bản game | bản gốc, bản đóng gói lại và bản Việt hoá PSVIETHOA, dù eboot giữ 30 FPS, mở sẵn 60 FPS hay mở khoá FPS |

### Đã sửa gì

- **Firmware 14.42**: dựng bằng SDK mới nhất. Bản chính thức gửi lên 14.42 là tự thoát, không báo gì.
- **Game 01.003.001** cho cả PPSA38500 và PPSA01547 (hồ sơ của jamesst20, PR #281).
- **Bản game đã sửa giới hạn FPS trong eboot**: trước bị coi là bản lạ. Giờ chế độ trên 30 FPS dùng luôn; chế độ 30 → 60
  trả giới hạn gốc cho lần chạy đó. Không sửa gì trên ổ đĩa.
- **Máy không cho đọc mã game khi đang chạy**: vẫn nhận đúng phiên bản, không báo nhầm "không hỗ trợ".
- **Xung đột với bản Việt hoá 01.003.001**: hai bên ghi trùng một vùng nhớ, đã dời.
- **Chỉ ghi vào game khi đã biết chắc phiên bản**, và chỉ vào đúng lần mở game đã chuẩn bị.
- **Máy vào game chậm**: chờ 90 giây thay vì 30.
- **Trang cài đặt trên điện thoại/máy tính**: làm lại, có tìm kiếm và khung xem FPS trực tiếp.

### Cách dùng

Hướng dẫn từng bước có ảnh, gồm cả cách dùng `Lossless.dll`: **[HUONG_DAN_CAI_DAT.md](HUONG_DAN_CAI_DAT.md)**. Tóm tắt:

1. Bật ShadowMount+ trước (bản chính thức cũng cần).
2. Đóng game, gửi **một** tệp `.elf` lên cổng 9021. Màn hình báo tên phiên bản và PSVIETHOA là đã nhận.
3. Mở game, bấm tạm dừng: Settings > FGNG Settings.

Đang dùng FGNG chính thức: đóng game rồi gửi tệp này, cài đặt cũ vẫn giữ.
Có lỗi thì xem `/data/ps5-fg-ng/status.txt` (dòng `code=`, `why=`, `frame_limit=`) và gửi kèm `report.zip` cùng thư mục.

### LSFG 4.0

Tệp `ps5-fg-ng-1.0.0-psvh1-lsfg4.elf` cần thêm gói `lsfg4.ngp` bạn tự tạo từ `Lossless.dll` 3.3.0.0 của mình bằng trang
[docs/builder](https://swordpdf.github.io/ps5-fgng/builder/), rồi chép vào `/data/ps5-fg-ng/lsfg4.ngp`. Không chia sẻ
`Lossless.dll` hay gói này.

## Building

`make all` as upstream, or without the PS5 shader compiler: `tools/psvh/extract_blobs.py` and
`tools/psvh/build_loader.sh`.
