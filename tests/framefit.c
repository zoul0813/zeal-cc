int parameter(int value) {
    char padding[122];
    return value;
}

int byte_parameter(char value) {
    char padding[123];
    return value;
}

int main() {
    char padding[126];
    int last = 0x1234;
    if (parameter(last) != 0x1234) return 1;
    if (byte_parameter(201) != 201) return 2;
    return 55;
}
