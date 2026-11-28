int count = 0;

int bump() {
    count = count + 1;
    return count;
}

int main() {
    int i = 1;
    i++;
    7 + bump();
    if (count != 1) return 10;
    return i;
}

int following() {
    return 3;
}
