signed int x;
int data[2];
signed int *ptr;
int check(int x) {
    int total = x;
    {
        int before = x;
        char x = 55;
        char guard = 9;
        x++;
        if (before != 600 || x != 56 || guard != 9) return 1;
    }
    {
        int x[2];
        x[0] = 513;
        x[1] = 514;
        if (x[1] - x[0] != 1) return 2;
    }
    if (total != x) return 3;
    return x;
}
int main() {
    int result = 0;
    char bytes[2];
    x = -300;
    if (x != -300 || check(600) != 600) return 1;
    {
        unsigned char x = 250;
        signed char data[2];
        char *ptr;
        ptr = bytes;
        data[0] = -3;
        bytes[1] = 66;
        if (data[0] >= 0 || x < 200) return 2;
        ptr++;
        if (*ptr != 66) return 3;
    }
    data[1] = 1000;
    if (data[1] != 1000 || x != -300) return 4;
    int i = 42;
    for (int i = 0; i < 3; i++) {
        result = result + i;
        char i = 100;
        result = result + i;
    }
    for (char i = 1; i < 3; i++) result = result + i;
    if (i != 42 || result != 306) return 5;
    for (int i = 0; i < 2; i++) char i = 5;
    return 59;
}
