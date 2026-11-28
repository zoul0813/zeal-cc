unsigned char quotient(int value) {
    return value / 256;
}

signed char negative() {
    return -1;
}

int main() {
    char flag = (255 + 1) == 0;
    unsigned char a = 255;
    unsigned char b = 1;
    unsigned char high = (a + b) >> 8;
    int mask = 0x100;
    signed char c = -1;
    signed char *p = &c;
    unsigned char bytes[1];
    if (flag) return 1;
    if (high != 1) return 2;
    if (quotient(512) != 2) return 3;
    flag = !(255 + 1);
    if (flag) return 4;
    if (!(mask & 0x100)) return 5;
    if (*p != c) return 6;
    if (negative() != c) return 7;
    if (~b == 254) return 8;
    if (-b != 65535) return 9;
    bytes[0] = (a * 3) % 256;
    if (bytes[0] != 253) return 10;
    *p = (a + b) >> 8;
    if (c != 1) return 11;
    c = -1;
    if (c == a) return 12;
    return 50;
}
