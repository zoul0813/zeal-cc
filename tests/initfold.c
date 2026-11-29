int sum = 2 + 3 * 4;
signed int neg = -1;
signed int quotient = -7 / 2;
signed int remainder = -7 % 2;
int mixed = -1 / 2U;
char narrow = 0xffff + 3;
int bits = (~0x1234 ^ 0x00ff) & 0xffff;
int truth = (-2 < 1) && (0x8000 > 3) && (0 || 256);
int skipped = 0 && (1 / 0);
char *nil = 4 - 4;
int main() {
    if (sum != 14 || neg != 0xffff) return 1;
    if (quotient != -3 || remainder != -1) return 2;
    if (mixed != 32767 || narrow != 2 || bits != 0xed34) return 3;
    if (!truth || skipped || nil) return 4;
    return 60;
}
