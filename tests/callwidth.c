int saved = 0;

int save(int value) {
    saved = value;
    return value;
}

int returned() {
    return save(255 + 1);
}

int main() {
    save(255 + 1);
    if (saved != 256) return 1;
    if (returned() != 256) return 2;
    save(1000);
    if (saved != 1000) return 3;
    return 47;
}
