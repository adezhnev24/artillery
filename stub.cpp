// В libucrt.a есть wctob и btowc, но нет их "импортных" символов __imp_*,
// на которые ссылается статический libstdc++. Создаём эти символы сами.
// Типы объявлены вручную без dllimport (wint_t на Windows это unsigned short).
extern "C" {
    int wctob(unsigned short c);
    unsigned short btowc(int c);

    int (*__imp_wctob)(unsigned short) = wctob;
    unsigned short (*__imp_btowc)(int) = btowc;
}
