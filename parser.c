#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"

// satır başındaki boşlukları silme
char* trim_leading_whitespace(char* str) {
    while (isspace((unsigned char)*str)) {
        str++;
    }
    return str;
}

CommandRecord* parse_file(const char* filename, int* total_records) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Hata: %s dosyasi acilamadi!\n", filename);
        return NULL;
    }

    int capacity = 10;
    int count = 0;
    CommandRecord* records = (CommandRecord*)malloc(capacity * sizeof(CommandRecord));

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char* trimmed_line = trim_leading_whitespace(line);

        // Skip empty lines and comments
        if (*trimmed_line == '\0' || *trimmed_line == '#') {
            continue;
        }

        // Split line by semicolons and newlines
        char* cmd_token = strtok(trimmed_line, ";\n");

        while (cmd_token != NULL) {
            // Resize array if full
            if (count >= capacity) {
                capacity *= 2;
                records = (CommandRecord*)realloc(records, capacity * sizeof(CommandRecord));
            }

            CommandRecord current_record;
            memset(&current_record, 0, sizeof(CommandRecord));

            char cmd_name[20];
            long long arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0;
            
            // Parse command name and arguments
            int num_items = sscanf(cmd_token, "%19s %lld %lld %lld %lld", cmd_name, &arg1, &arg2, &arg3, &arg4); 
            //burda statik dizi olmasına rağmen gereğinden fazla input verilirse de taşma yapmaz.

            if (num_items > 0) {
                strcpy(current_record.command, cmd_name);
                current_record.arg_count = num_items - 1;
                
                if (num_items > 1) current_record.args[0] = arg1;
                if (num_items > 2) current_record.args[1] = arg2;
                if (num_items > 3) current_record.args[2] = arg3;
                if (num_items > 4) current_record.args[3] = arg4;

                records[count] = current_record;
                count++;
            }

            cmd_token = strtok(NULL, ";\n");
        }
    }

    fclose(file);
    *total_records = count;
    return records;
}