int other = 0x4567;

int *global_ptr;

int replace(int *where, int value) {
    *where = value;
    return *where;
}

int main() {
    int words[2];
    int *p;
    int **pp = &p;
    int readback;
    char bytes[2];
    char *byte;
    p = words;
    words[0] = 1000;
    words[1] = 0x1234;
    if (*p != 1000) return 1;
    readback = (*p = 513);
    if (readback != 513) return 2;
    if (words[0] != 513) return 3;
    if (words[1] != 0x1234) return 4;
    if (*pp != p) return 5;
    *pp = &other;
    if (p != &other) return 6;
    if (*p != 0x4567) return 7;
    byte = bytes;
    bytes[1] = 77;
    if ((*byte = 300) != 44) return 8;
    if (*byte != 44) return 9;
    if (bytes[1] != 77) return 10;
    global_ptr = &other;
    if (replace(global_ptr, 0x3210) != 0x3210) return 11;
    *global_ptr = 0x5678;
    if (*global_ptr != 0x5678) return 12;
    if (other != 0x5678) return 13;
    return 53;
}
