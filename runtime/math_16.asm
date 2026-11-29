; 16-bit mul/div/mod

; Multiply HL by DE (unsigned), result in HL
__mul_hl_de:
    ld b, h
    ld c, l
    ld hl, 0
    ld a, 16
__mul_hl_de_l:
    bit 0, e
    jr z, __mul_hl_de_s
    add hl, bc
__mul_hl_de_s:
    sla c
    rl b
    srl d
    rr e
    dec a
    jr nz, __mul_hl_de_l
    ret

; Divide HL by DE (unsigned), quotient in HL
__div_hl_de:
    ld a, d
    or e
    jr nz, __div_hl_de_f
    ld hl, 0
    ret
__div_hl_de_f:
    ld a, h
    or d
    jr nz, __div_hl_de_l
    ld a, l
    ld l, e
    call __div_a_l
    ld l, a
    ld h, 0
    ret
__div_hl_de_l:
    ld bc, 0
__div_hl_de_i:
    or a
    sbc hl, de
    jr c, __div_hl_de_d
    inc bc
    jr __div_hl_de_i
__div_hl_de_d:
    add hl, de
    ld h, b
    ld l, c
    ret

; Modulo HL by DE (unsigned), remainder in HL
__mod_hl_de:
    ld a, d
    or e
    jr nz, __mod_hl_de_f
    ld hl, 0
    ret
__mod_hl_de_f:
    ld a, h
    or d
    jr nz, __mod_hl_de_l
    ld a, l
    ld l, e
    call __mod_a_l
    ld l, a
    ld h, 0
    ret
__mod_hl_de_l:
    or a
    sbc hl, de
    jr c, __mod_hl_de_d
    jr __mod_hl_de_l
__mod_hl_de_d:
    add hl, de
    ret

; Signed division truncates toward zero. The remainder takes the dividend sign.
__sdiv_hl_de:
    ld a, h
    xor d
    push af
    call __abs_pair
    call __div_hl_de
    jr __signed_result

__smod_hl_de:
    ld a, h
    push af
    call __abs_pair
    call __mod_hl_de
__signed_result:
    pop af
    bit 7, a
    ret z
    jp __neg_hl

; Unsigned magnitudes include 0x8000 for the most negative signed word.
__abs_pair:
    bit 7, h
    call nz, __neg_hl
    bit 7, d
    ret z
    ex de, hl
    call __neg_hl
    ex de, hl
    ret

__neg_hl:
    xor a
    sub l
    ld l, a
    sbc a, a
    sub h
    ld h, a
    ret
