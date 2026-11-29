signed int negative() { return -7; }
signed char byte() { return -3; }
signed int words[2];
void **point;
int pointer_order() {
    char local;
    void *addr = &local;
    point = &addr;
    return *point != 0 && *point >= 0;
}

int check_arithmetic() {
    signed int min = 0x8000;
    signed int max = 0x7fff;
    signed int n = negative();
    signed int p = 2;
    signed char b = byte();
    unsigned char u = 255;
    unsigned int wide = 2;
    if (!(min < max) || min >= max || !(max > min) || max <= min) return 1;
    if (!(min <= min) || !(max >= max) || n > n || n < n) return 2;
    if (n / p != -3 || n % p != -1) return 3;
    if (7 / -2 != -3 || 7 % -2 != 1) return 4;
    if (n / -2 != 3 || n % -2 != -1) return 5;
    if (min / 256 != -128 || min % 256 != 0) return 6;
    if (b / 2 != -1 || b % 2 != -1 || b >= u) return 7;
    if (negative() / 2 != -3 || byte() >= 0) return 8;
    if (n < wide || n / 2U != 32764 || n % wide != 1) return 9;
    if (min / -1 != min) return 16;
    return 0;
}

int check_stored_values() {
    signed int n = negative();
    signed int p = 2;
    signed int *ptr = &n;
    words[1] = n;
    if (words[1] / 2 != -3 || *ptr >= 0) return 10;
    if ((n = 0xfff9U) / 2 != -3 || (words[1] = n) >= 0) return 11;
    if ((n + p) / 2 != -2 || (n << 0U) >= 0) return 12;
    if (n++ / 2 != -3 || n != -6) return 13;
    if ((n >> 1) != 0x7ffd || n % 3 != 0) return 14;
    int plain = 0xffff;
    char plain_byte = 255;
    if (plain <= 0 || plain / 2 != 32767 || plain_byte <= 0) return 15;
    if (n / 0 != 0 || n % 0 != 0) return 16;
    return 0;
}

int main() {
    int result = check_arithmetic();
    if (result) return result;
    result = check_stored_values();
    if (result) return result;
    if (!pointer_order()) return 17;
    return 58;
}
