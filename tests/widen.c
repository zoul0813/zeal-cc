int from_array(signed char *values) {
    return values[0];
}

int main() {
    signed char c = 255;
    int prior = 1234;
    signed int value = c;
    char narrow = 0;
    int wide = 0;
    if (value != 65535) return 1;
    narrow = wide = 300;
    if (narrow != 44) return 2;
    if (wide != 300) return 3;
    signed char values[1];
    values[0] = -1;
    int initialized = values[0];
    if (initialized != 65535) return 4;
    wide = values[0];
    if (wide != 65535) return 5;
    if (from_array(values) != 65535) return 6;
    return 42;
}
