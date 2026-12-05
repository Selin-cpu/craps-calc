#define TESTING
#include "../src/craps.c"
#include <math.h>

int failed = 0;

int near(double a, double b) {
    return fabs(a - b) < 0.0001;
}

void check(const char *name, int ok) {
    if (ok) {
        printf("PASS: %s\n", name);
    } else {
        printf("FAIL: %s\n", name);
        failed++;
    }
}

int main(void) {
    check("7 has 6 ways", ways(7) == 6);
    check("2 has 1 way", ways(2) == 1);
    check("13 has 0 ways", ways(13) == 0);
    check("pass = 244/495", near(passChance(), 244.0 / 495.0));
    check("place 6 = 5/11", near(winChance("place", 6), 5.0 / 11.0));
    check("place 7 is invalid", winChance("place", 7) < 0);
    check("place 4 pays 9:5", near(payout("place", 4), 1.8));
    check("pass house edge 1.41%", near(expectedValue("pass", 100, 0), -1.4141));
    return failed;
}