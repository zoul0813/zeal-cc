int calls = 0;

int touch() {
    calls++;
    return 1;
}

int main() {
    char zero = 0;
    char *p = &zero;
    int word = 256;
    if (*p && touch()) return 1;
    if (word && *p) return 2;
    if (!(word || touch())) return 3;
    if (calls != 0) return 4;
    if (!(*p || touch())) return 5;
    if (calls != 1) return 6;
    if (*p && (touch() + (word >> 1) + (word >> 2) + (word >> 3)
                     + (word >> 4) + (word >> 5) + (word >> 6))) return 7;
    if (calls != 1) return 8;
    if (!((p = "x") && *p)) return 9;
    return 51;
}
