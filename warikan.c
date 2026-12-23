// SPDX-FileCopyrightText: 2026 Takumi Tani
// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PEOPLE 100
#define MAX_AMOUNT 1000000000LL

typedef struct {
    char name[64];
    long long paid;
    long long balance;
    int order;
} Person;

static int by_paid_desc(const void *a, const void *b)
{
    const Person *x = a, *y = b;
    if (x->paid != y->paid)
        return x->paid < y->paid ? 1 : -1;
    return x->order - y->order;
}

static int read_people(Person p[])
{
    char line[256], name[256], amount[256], extra[2];
    int n = 0, lineno = 0, i;

    while (fgets(line, sizeof line, stdin) != NULL) {
        int fields;

        lineno++;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            fprintf(stderr, "warikan: %d行目が長すぎます\n", lineno);
            exit(EXIT_FAILURE);
        }

        fields = sscanf(line, "%255s %255s %1s", name, amount, extra);
        if (fields == EOF)
            continue;

        if (n >= MAX_PEOPLE) {
            fprintf(stderr, "warikan: 人数は%d人までです\n", MAX_PEOPLE);
            exit(EXIT_FAILURE);
        }

        if (fields == 2 && strlen(name) < sizeof p[0].name
            && strspn(amount, "0123456789") == strlen(amount)) {
            p[n].paid = strtoll(amount, NULL, 10);
            if (p[n].paid <= MAX_AMOUNT) {
                for (i = 0; i < n; i++) {
                    if (strcmp(p[i].name, name) == 0) {
                        fprintf(stderr, "warikan: %d行目の名前が重複しています\n", lineno);
                        exit(EXIT_FAILURE);
                    }
                }
                strcpy(p[n].name, name);
                p[n].order = n;
                n++;
                continue;
            }
        }

        fprintf(stderr, "warikan: %d行目が不正です(形式: 名前 支払額)\n", lineno);
        exit(EXIT_FAILURE);
    }
    if (ferror(stdin)) {
        fprintf(stderr, "warikan: 入力を読み込めません\n");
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
        printf("%s %s %lld\n", p[min].name, p[max].name, pay);
        p[max].balance -= pay;
        p[min].balance += pay;
    }
    if (fflush(stdout) == EOF || ferror(stdout)) {
        fprintf(stderr, "warikan: 出力できません\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
