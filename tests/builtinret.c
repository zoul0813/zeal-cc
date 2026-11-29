int main() {
    char *missing = "no-such-file";
    int dev = open(missing, 0);
    if ((dev & 0xff00) != 0xff00) return 1;
    if (putchar(321) != 65) return 2;
    if (fflush_stdout() != 0) return 3;
    if (putchar(10) != 10) return 4;
    if (fflush_stdout() != 0) return 5;
    int err = close(dev);
    if (err == 0 || (err & 0xff00) != 0) return 6;
    return 56;
}
