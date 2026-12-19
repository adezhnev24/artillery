extern "C" {
    int wctob(unsigned short c);
    unsigned short btowc(int c);

    int (*__imp_wctob)(unsigned short) = wctob;
    unsigned short (*__imp_btowc)(int) = btowc;
}
