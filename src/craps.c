#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ways(int total) {
    if (total < 2 || total > 12) return 0;
    if (total <= 7) return total - 1;
    return 13 - total;
}

double pointChance(int point) {
    int w = ways(point);
    return (double) w / (w + 6);
}

double passChance(void) {
    double p = (ways(7) + ways(11)) / 36.0;
    for (int n = 4; n <= 10; n++) {
        if (n != 7) {
            p += ways(n) / 36.0 * pointChance(n);
        }
    }
    return p;
}

int validPlace(int n) {
    return n == 4 || n == 5 || n == 6 || n == 8 || n == 9 || n == 10;
}

double winChance(const char *bet, int number) {
    if (strcmp(bet, "pass") == 0) return passChance();
    if (strcmp(bet, "dontpass") == 0) return 1.0 - passChance() - ways(12) / 36.0;
    if (strcmp(bet, "place") == 0 && validPlace(number)) return pointChance(number);
    return -1;
}

double loseChance(const char *bet, int number) {
    if (strcmp(bet, "dontpass") == 0) return passChance();
    return 1.0 - winChance(bet, number);
}

double payout(const char *bet, int number) {
    if (strcmp(bet, "place") == 0) {
        if (number == 4 || number == 10) return 9.0 / 5.0;
        if (number == 5 || number == 9)  return 7.0 / 5.0;
        return 7.0 / 6.0;
    }
    return 1.0;
}

double expectedValue(const char *bet, double amount, int number) {
    double win = winChance(bet, number);
    double lose = loseChance(bet, number);
    return amount * (win * payout(bet, number) - lose);
}

#ifndef TESTING
int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <pass|dontpass|place> <amount> [number]\n", argv[0]);
        return 1;
    }

    const char *bet = argv[1];
    double amount = atof(argv[2]);
    int number = (argc >= 4) ? atoi(argv[3]) : 0;

    double win = winChance(bet, number);
    if (win < 0 || amount <= 0) {
        printf("Error: invalid bet, enter amount or number\n");
        return 1;
    }

    double ev = expectedValue(bet, amount, number);
    printf("Bet: %s\n", bet);
    printf("Amount: %.2f\n", amount);
    printf("Win probability: %.2f%%\n", win * 100);
    printf("Payout if win: %.2f\n", amount * payout(bet, number));
    printf("Expected value: %.2f\n", ev);
    printf("House edge: %.2f%%\n", -ev / amount * 100);
    return 0;
}
#endif