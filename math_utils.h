#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include "parser.h"

// Temel Matematik Algoritmaları (Prototipler)
long long ebob_hesapla(long long a, long long b);
long long calculate_pow_mod(long long base, long long exp, long long mod);
int asal_kontrol(long long n);
long long calculate_mod_inverse(long long a, long long m);
long long euler_totient(long long n);

// main.c içerisinden çağrılacak olan Komut Yürütme (Wrapper) Fonksiyonları
void ebob_fonk_run(CommandRecord* record);
void pow_mod_run(CommandRecord* record);
void asal_kontrol_run(CommandRecord* record);
void inverse_fonk_run(CommandRecord* record);
void phi_fonk_run(CommandRecord* record);
void check_fonk_run(CommandRecord* record);

#endif