int main() {
    int words[257];
    words[0] = 11;
    words[128] = 22;
    words[256] = 33;
    if (words[0] != 11) return 1;
    if (words[128] != 22) return 2;
    if (words[256] != 33) return 3;
    return 45;
}
