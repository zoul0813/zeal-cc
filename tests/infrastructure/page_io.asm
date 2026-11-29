; Run against the installed runtime. Only the source addresses differ.
  org 0x4000
  ld de, 0x7ffc
  call check_path
  or a
  jp nz, _exit
  ld de, 0xbffc
  call check_path
  or a
  jp nz, _exit

; A path without a terminator in PATH_MAX bytes must fail before open.
  ld hl, 0xbffc
  ld b, 128
fill_path:
  ld (hl), 65
  inc hl
  djnz fill_path
  ld bc, 0xbffc
  ld h, 0
  call _open
  cp 0xf2
  ld a, 1
  jp nz, _exit
; Write a known pattern spanning three pages to HostFS and verify every
; byte from the host, including the two fragments at either end.
  ld hl, 0x7ffc
  ld bc, 0x4008
span_fill:
  ld (hl), l
  inc hl
  dec bc
  ld a, b
  or c
  jr nz, span_fill
  ld bc, span_name
  ld h, 0x11          ; O_WRONLY | O_CREAT
  call _open
  bit 7, a
  jp nz, _exit
  push af
  ld h, a
  ld l, 1
  ld de, 0x7ffc
  ld bc, 0x4008
  call _page_io
  or a
  jp nz, _exit
  ld hl, 0x4008
  sbc hl, bc
  ld a, 4
  jp nz, _exit
  pop af
  call _close
  or a
  jp nz, _exit
  ld a, 62
  jp _exit

check_path:
  push de
  ld hl, filename
  ld bc, 11
  ldir
  pop bc
  ld h, 0
  call _open
  bit 7, a
  ret nz
  push af
; The six-byte fixture starts in a crossing destination. read() returns
; four bytes from the first syscall without blocking for more input.
  ld hl, count
  ld (hl), 12
  push hl
  ld hl, 0xbffc
  push hl
  ld l, a
  ld h, 0
  push hl
  call read
  pop hl
  pop hl
  pop hl
  or a
  jr nz, failed
  ld hl, (count)
  ld bc, 4
  or a
  sbc hl, bc
  jr nz, failed
  pop af
  push af
  ld h, a
  ld l, 0
  ld de, 0xc000
  ld bc, 8
  call _page_io
  or a
  jr nz, failed
  ld hl, 2
  sbc hl, bc
  jr nz, failed
  ld a, (0xc001)
  cp 10
  jr nz, failed
  ld hl, 1
  ld de, 0xbffc
  ld bc, 6
  call _page_io
  or a
  jr nz, failed
  ld hl, 6
  sbc hl, bc
  jr nz, failed
  pop af
  jp _close
failed:
  pop af
  ld a, 3
  ret
filename:
  .dm "pagein.txt"
  .db 0
count:
  .dw 0
span_name:
  .dm "spanout.dat"
  .db 0
