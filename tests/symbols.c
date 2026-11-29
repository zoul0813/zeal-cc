int Value = 1;
int value = 2;

int Foo() {
    goto Done;
done:
    return 99;
Done:
    return Value;
}

int foo() {
    goto done;
Done:
    return 99;
done:
    return value;
}

int Foo_Done() { return 4; }
int _start() { return 8; }
int close() { return 16; }
int _v0000() { return 17; }
int hl() { return 32; }
int long_identifier_1262() { return 64; }
int long_identifier_3400() { return 128; }

int main() {
    int *upper = &Value;
    int *lower = &value;
    if (*upper != 1 || *lower != 2) return 5;
    if (_v0000() != 17 || fflush_stdout() != 0) return 6;
    if (Foo() != 1 || foo() != 2) return 1;
    if (Foo_Done() != 4 || _start() != 8) return 2;
    if (close() != 16 || hl() != 32) return 3;
    if (long_identifier_1262() != 64 || long_identifier_3400() != 128) return 4;
    return 57;
}
