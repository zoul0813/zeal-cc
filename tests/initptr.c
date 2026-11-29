int *p = &word;
char *message = "ok";
char *array = exact;
int word = 300;
char exact[2] = "hi";
char padded[4] = "x";
char *get_message() { return message; }
int check_padding() {
    char large[301] = "Z";
    return large[0] == 'Z' && large[1] == 0 && large[300] == 0;
}
int main() {
    char local[6] = "hi";
    char full[2] = "ab";
    char empty[3] = "";
    char *alias = local;
    char *result = get_message();
    if (*p != 300 || array[1] != 'i' || result[1] != 'k') return 1;
    if (padded[0] != 'x' || padded[3] || full[1] != 'b' || empty[2]) return 2;
    if (*alias != 'h' || alias[1] != 'i' || alias[2] || alias[5]) return 3;
    message = full;
    result = get_message();
    if (*result != 'a') return 4;
    char dev = open("h:/tests/zealos.txt", 0);
    if (close(dev)) return 5;
    if (!check_padding()) return 6;
    return 61;
}
