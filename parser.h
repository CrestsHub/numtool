#ifndef PARSER_H
#define PARSER_H

typedef struct {
    char command[20];
    long long args[4];
    int arg_count;
    char result[100];
    int is_error; 
} CommandRecord;

// dosyayı okuyup dinamik dizi döndüren ana ayrıştırma fonksiyonu
CommandRecord* parse_file(const char* filename, int* total_records);

#endif