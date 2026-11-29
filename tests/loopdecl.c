int main() {
    int visits = 0;
    for (int a = 0; a < 1; a++) {
        for (int b = 0; b < 1; b++) {
            for (int c = 0; c < 1; c++) {
                for (int d = 0; d < 1; d++) {
                    for (int e = 0; e < 1; e++)
                        for (int f = 0; f < 1; f++)
                            for (int g = 0; g < 1; g++)
                                for (int h = 0; h < 1; h++) visits++;
                }
            }
        }
    }
    return visits;
}
