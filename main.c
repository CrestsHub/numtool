//443583 Hasan Karaca
//443517 Mehmet Reşat Çatan

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "math_utils.h"

int main(int argc, char* argv[]) {
    // argüman kontrolü 
    if (argc != 3) {
        printf("Hata: Hatali kullanim!\n");
        printf("Kullanim: %s <giris_dosyasi> <cikis_dosyasi>\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];
    const char* output_file = argv[2];

    // parserla komutları Dinamik Diziye Aktarma
    int total_records = 0;
    CommandRecord* records = parse_file(input_file, &total_records);

    if (records == NULL) {
        return 1;
    }

    // output
    FILE* out = fopen(output_file, "w");
    if (!out) {
        printf("Hata: Cikti dosyasi olusturulamadi!\n");
        free(records);
        return 1;
    }

     // run
    for (int i = 0; i < total_records; i++) {
        
        if (strcmp(records[i].command, "GCD") == 0) {
             ebob_fonk_run(&records[i]);
        } 
        else if (strcmp(records[i].command, "POW") == 0) {
             pow_mod_run(&records[i]);
        }
        else if (strcmp(records[i].command, "PRIME") == 0) {
             asal_kontrol_run(&records[i]);
        }
        else if (strcmp(records[i].command, "INV") == 0) {
             inverse_fonk_run(&records[i]);
        }
        else if (strcmp(records[i].command, "PHIN") == 0 || strcmp(records[i].command, "PHI") == 0) {
             phi_fonk_run(&records[i]);
        }
        else if (strcmp(records[i].command, "CHECK") == 0) {
             check_fonk_run(&records[i]);
        }
        
        // sonuclar
        fprintf(out, "%s\n", records[i].result);
    }

    // free ve close
    fclose(out);
    free(records); // diziyi serbest bırakarak memory leak'i onluyoruz.
    
    printf("Islem basariyla tamamlandi. Sonuclar '%s' dosyasina yazildi.\n", output_file);
    
    return 0;
}