int words[257];
char padded[512] = "A";
int guard = 0x1234;

int main() {
    if (words[127] != 0) return 1;
    words[127] = 0x1234;
    words[256] = 0x4321;
    if (words[127] != 0x1234) return 2;
    if (words[256] != 0x4321) return 3;
    if (padded[0] != 'A') return 4;
    if (padded[1] != 0) return 5;
    if (padded[511] != 0) return 6;
    padded[511] = 'Z';
    if (guard != 0x1234) return 7;
    return 46;
}
