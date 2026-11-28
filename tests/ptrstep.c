int *value;

int main() {
    int value = 4;
    int words[3];
    int *p;
    int *old;
    int *slots[2];
    int **pp;
    char bytes[2];
    char *c;
    words[0] = 11;
    words[1] = 22;
    words[2] = 33;
    p = words;
    old = p++;
    if (*old != 11) return 1;
    if (*p != 22) return 2;
    old = ++p;
    if (*old != 33) return 3;
    old = p--;
    if (*old != 33) return 4;
    old = --p;
    if (*old != 11) return 5;
    c = bytes;
    bytes[1] = 77;
    ++c;
    if (*c != 77) return 6;
    slots[0] = words;
    slots[1] = ++p;
    pp = slots;
    pp++;
    if (*pp != p) return 7;
    if (++value != 5) return 8;
    return 54;
}
