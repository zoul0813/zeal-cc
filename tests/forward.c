int main() {
    if (later() != 256) return 1;
    if (small() != 23) return 2;
    return 48;
}

int later() {
    return 256;
}

char small() {
    return 23;
}
