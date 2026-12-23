 /*
 * Copyright (c) 2026 Takumi Tani
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PEOPLE 100
#define MAX_AMOUNT 1000000000LL

typedef struct {
    char name[64];
    long long paid;
    long long balance;
} Person;

static int by_paid_desc(const void *a, const void *b)
{
    const Person *x = a, *y = b;
    return (x->paid < y->paid) - (x->paid > y->paid);
}

static int read_people(Person p[])
{
    char line[256], amount[32], extra[2], *end;
    int n = 0, lineno = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        char name[64];
        int fields;

        lineno++;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            fprintf(stderr, "warikan: %d行目が長すぎます\n", lineno);
            exit(EXIT_FAILURE);
        }

        fields = sscanf(line, "%63s %31s %1s", name, amount, extra);
        if (fields == EOF)
            continue;

        if (n >= MAX_PEOPLE) {
            fprintf(stderr, "warikan: 人数は%d人までです\n", MAX_PEOPLE);
            exit(EXIT_FAILURE);
        }

        if (fields == 2) {
            p[n].paid = strtoll(amount, &end, 10);
            if (*end == '\0' && p[n].paid >= 0 && p[n].paid <= MAX_AMOUNT) {
                strcpy(p[n].name, name);
                n++;
                continue;
            }
        }

        fprintf(stderr, "warikan: %d行目が不正です(形式: 名前 支払額)\n", lineno);
        exit(EXIT_FAILURE);
    }
    return n;
}

int main(void)
{
    static Person p[MAX_PEOPLE];
    int n, i;
    long long total = 0, share, rest;

    n = read_people(p);
    if (n == 0) {
        fprintf(stderr, "warikan: 入力がありません\n");
        return EXIT_FAILURE;
    }

    for (i = 0; i < n; i++)
        total += p[i].paid;
    share = total / n;
    rest = total % n;

    qsort(p, n, sizeof p[0], by_paid_desc);
    for (i = 0; i < n; i++)
        p[i].balance = p[i].paid - share - (i < rest ? 1 : 0);

    printf("合計 %lld円 / %d人 (1人あたり %lld円", total, n, share);
    if (rest > 0)
        printf("、%lld人は1円多く負担", rest);
    printf(")\n");

    for (;;) {
        int max = 0, min = 0;
        long long pay;

        for (i = 1; i < n; i++) {
            if (p[i].balance > p[max].balance) max = i;
            if (p[i].balance < p[min].balance) min = i;
        }
        if (p[max].balance == 0)
            break;

        pay = p[max].balance < -p[min].balance ? p[max].balance : -p[min].balance;
        printf("%s → %s %lld円\n", p[min].name, p[max].name, pay);
        p[max].balance -= pay;
        p[min].balance += pay;
    }
    return EXIT_SUCCESS;
}
