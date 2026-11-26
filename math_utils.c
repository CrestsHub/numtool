#include <stdio.h>
#include <string.h>
#include "math_utils.h"


// math utils algoritmaları

long long ebob_hesapla(long long a, long long b) {
    //(GCD)
    while (b != 0) {
        // ebob hesaplama için oklid algoritması 
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long calculate_pow_mod(long long taban, long long us, long long mod) {
    //(POW) üssü sürekli ikiye bölüp tabanın karesini alarak hesaplar 
    long long result = 1;
    taban = taban % mod; 

    while (us > 0) {
        if (us % 2 == 1) { // Üs tek ise sonuca çarp ve mod al
            result = (result * taban) % mod;
        }
        taban = (taban * taban) % mod; // Tabanın karesini al ve mod al
        us /= 2; // Üssü ikiye böl
    }
    return result;
}

int asal_kontrol(long long n) {
    //(PRIME) sayının asal olup olmadığını kontrol eder
    if (n <= 1) return 0;
    if (n == 2 || n == 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;

    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

long long calculate_mod_inverse(long long sayi, long long mod_current) {
    //(INV)
    // sayi ile mod aralarında asal değilse, zaten tersi yoktur.
    if (ebob_hesapla(sayi, mod_current) != 1) {
        return -1; 
    }

    // ilk halini saklıyoruz. sonuç negatif çıkarsa ilk haliyle toplicaz
    long long input_mod = mod_current; 
    long long temp; 
    long long bolum;
    
    long long x_0 = 0; 
    long long x_1 = 1;

    //mod zaten 1 ise tersi her zaman 0.
    if (mod_current == 1) return 0;

    // normal EBOB bulur gibi sayıyı moda böle böle 1e kadar iniyoruz.
    while (sayi > 1) {
        
        bolum = sayi / mod_current;      // Sayıda mod kaç kere var?
        
        temp = mod_current;           
        mod_current = sayi % mod_current; // yeni mod = kalan.
        sayi = temp;                  // sayıyı da eski moda eşitleyip bir alt basamağa iniyoruz.
        
        temp = x_0;                                
        x_0 = x_1 - bolum * x_0; // her adımda katsayıyı bölümle çarparak geriye doğru güncelliyoruz.
        x_1 = temp;
    }

    // sonuç (x_1) negatif bir değer olabilir.
    // modüler ters pozitif olmalıdır. ilk mod değerini ekliyoruz.
    if (x_1 < 0) {
        x_1 += input_mod;
    }
    
    return x_1;
}

long long euler_totient(long long n) {
    //(PHI)
    long long result = n;
    
    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) {
                n /= p;
            }
            // Hassasiyet kaybını önlemek için float/double kullanmadan tam sayı bölmesi
            result = result - (result / p); 
        }
    }
    // Döngü bittiğinde n hala 1'den büyükse, kendisi bir asal çarpandır
    if (n > 1) {
        result = result - (result / n);
    }
    return result;
}


//komutları çalıştırma

void ebob_fonk_run(CommandRecord* record) {
    //GCD
    long long a = record->args[0];
    long long b = record->args[1];

    if (a <= 0 || b <= 0) {
        sprintf(record->result, "%s %lld %lld -> ERROR_INVALID_INPUT", record->command, a, b);
        record->is_error = 1;
    } else {
        long long res = ebob_hesapla(a, b);
        sprintf(record->result, "%s %lld %lld -> %lld", record->command, a, b, res);
    }
}

void pow_mod_run(CommandRecord* record) {
    //POW
    long long taban = record->args[0];
    long long exp = record->args[1];
    long long mod = record->args[2];

    if (mod <= 0 || exp < 0) {
        sprintf(record->result, "%s %lld %lld %lld -> ERROR_INVALID_INPUT", record->command, taban, exp, mod);
        record->is_error = 1;
    } else {
        long long res = calculate_pow_mod(taban, exp, mod);
        sprintf(record->result, "%s %lld %lld %lld -> %lld", record->command, taban, exp, mod, res);
    }
}

void asal_kontrol_run(CommandRecord* record) {
    //PRIME
    long long n = record->args[0];

    if (n < 2) { // Asallık 2'den küçük sayılar için tanımsız veya PDF'e göre hata
        sprintf(record->result, "%s %lld -> ERROR_INVALID_INPUT", record->command, n);
        record->is_error = 1;
    } else {
        int is_p = asal_kontrol(n);
        sprintf(record->result, "%s %lld -> %s", record->command, n, is_p ? "YES" : "NO");
    }
}

void inverse_fonk_run(CommandRecord* record) {
    //(INV)
    long long a = record->args[0];
    long long m = record->args[1];

    if (m <= 0) {
        sprintf(record->result, "%s %lld %lld -> ERROR_INVALID_INPUT", record->command, a, m);
        record->is_error = 1;
        return;
    }

    long long res = calculate_mod_inverse(a, m);
    if (res == -1) {
        sprintf(record->result, "%s %lld %lld -> ERROR_NO_INVERSE", record->command, a, m);
        record->is_error = 1;
    } else {
        sprintf(record->result, "%s %lld %lld -> %lld", record->command, a, m, res);
    }
}

void phi_fonk_run(CommandRecord* record) {
    //(PHI)
    long long n = record->args[0];

    if (n < 1) {
        sprintf(record->result, "%s %lld -> ERROR_INVALID_INPUT", record->command, n);
        record->is_error = 1;
    } else {
        long long res = euler_totient(n);
        sprintf(record->result, "%s %lld -> %lld", record->command, n, res);
    }
}

void check_fonk_run(CommandRecord* record) {
    //CHECK sadece INV nin sağlamasını yapar.
    long long a = record->args[0];
    long long m = record->args[1];

    if (m <= 0) {
        sprintf(record->result, "%s %lld %lld -> FAILED", record->command, a, m);
        record->is_error = 1;
        return;
    }

    long long inv = calculate_mod_inverse(a, m);
    
    if (inv == -1) {
        sprintf(record->result, "%s %lld %lld -> ERROR_NO_INVERSE", record->command, a, m);
        record->is_error = 1;
    } else {
        // Tersin doğruluğunu test et (A * A_inv) % M == 1 olmalı
        long long test_val = (a % m * inv % m) % m;
        
        // Negatif a durumunda modülün pozitif çalıştığından emin olmak için
        if (test_val < 0) test_val += m;

        if (test_val == 1) {
            sprintf(record->result, "%s %lld %lld -> CORRECT", record->command, a, m);
        } else {
            sprintf(record->result, "%s %lld %lld -> FAILED", record->command, a, m);
            record->is_error = 1;
        }
    }
}