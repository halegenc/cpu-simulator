#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int registers[32] = {0};
int memory[1024] = {0};

typedef struct {
    char name[64];
    int line_index;
} Label;

int get_reg_index(const char *reg_str) {
    return atoi(reg_str + 1);
}

int get_value(const char *arg) {
    if (arg[0] == '$') {
        return registers[get_reg_index(arg)];
    }
    if (arg[0] == '[') {
        if (arg[1] == '$') {
            int addr = registers[atoi(arg + 2)];
            return memory[addr];
        }
        int addr = atoi(arg + 1);
        return memory[addr];
    }
    return atoi(arg);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Kullanim: ./cpu.exe dosya.txt\n");
        return 1;
    }

    char lines[500][256];
    int line_count = 0;

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Dosya acilamadi!\n");
        return 1;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *comment = strstr(buffer, "//");
        if (comment != NULL) {
            *comment = '\0';
        }

        int len = strlen(buffer);
        while (len > 0 && isspace((unsigned char)buffer[len - 1])) {
            buffer[len - 1] = '\0';
            len--;
        }

        char *start = buffer;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start++;
        }

        if (strlen(start) == 0) {
            continue;
        }

        strcpy(lines[line_count], start);
        line_count++;
    }
    fclose(file);

    Label labels[100];
    int label_count = 0;

    for (int i = 0; i < line_count; i++) {
        if (strchr(lines[i], ' ') == NULL) {
            strcpy(labels[label_count].name, lines[i]);
            labels[label_count].line_index = i;
            label_count++;
        }
    }

    int pc = 0;
    int steps = 0;
    int max_steps = 10000;

    while (pc < line_count) {
        steps++;
        if (steps > max_steps) {
            printf("HATA (Satir %d): Maksimum islem adimi (%d) asildi! Sonsuz dongu olabilir.\n", pc + 1, max_steps);
            return 1;
        }

        if (strchr(lines[pc], ' ') == NULL) {
            pc++;
            continue;
        }

        char opcode[16];
        sscanf(lines[pc], "%s", opcode);

        if (strcmp(opcode, "LOAD") == 0) {
            char arg1[32], arg2[32];
            if (sscanf(lines[pc], "%*s %s %s", arg1, arg2) != 2) {
                printf("HATA (Satir %d): LOAD komutu 2 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            int reg_idx = get_reg_index(arg1);
            registers[reg_idx] = get_value(arg2);
        } else if (strcmp(opcode, "STORE") == 0) {
            char arg1[32], arg2[32];
            if (sscanf(lines[pc], "%*s %s %s", arg1, arg2) != 2) {
                printf("HATA (Satir %d): STORE komutu 2 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            int val = get_value(arg1);
            int addr = 0;
            if (arg2[1] == '$') {
                addr = registers[atoi(arg2 + 2)];
            } else {
                addr = atoi(arg2 + 1);
            }
            memory[addr] = val;
        } else if (strcmp(opcode, "ADD") == 0) {
            char arg1[32], arg2[32], arg3[32];
            if (sscanf(lines[pc], "%*s %s %s %s", arg1, arg2, arg3) != 3) {
                printf("HATA (Satir %d): ADD komutu 3 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            int reg_idx = get_reg_index(arg1);
            registers[reg_idx] = get_value(arg2) + get_value(arg3);
        } else if (strcmp(opcode, "SUB") == 0) {
            char arg1[32], arg2[32], arg3[32];
            if (sscanf(lines[pc], "%*s %s %s %s", arg1, arg2, arg3) != 3) {
                printf("HATA (Satir %d): SUB komutu 3 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            int reg_idx = get_reg_index(arg1);
            registers[reg_idx] = get_value(arg2) - get_value(arg3);
        } else if (strcmp(opcode, "XOR") == 0) {
            char arg1[32], arg2[32], arg3[32];
            if (sscanf(lines[pc], "%*s %s %s %s", arg1, arg2, arg3) != 3) {
                printf("HATA (Satir %d): XOR komutu 3 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            int reg_idx = get_reg_index(arg1);
            registers[reg_idx] = get_value(arg2) ^ get_value(arg3);
        } else if (strcmp(opcode, "PRINT") == 0) {
            char *arg = strchr(lines[pc], ' ');
            if (arg != NULL) {
                while (*arg == ' ') {
                    arg++;
                }
                if (arg[0] == '"') {
                    arg++;
                    char *end_quote = strrchr(arg, '"');
                    if (end_quote != NULL) {
                        *end_quote = '\0';
                    }
                    printf("%s\n", arg);
                } else {
                    printf("%d\n", get_value(arg));
                }
            }
        } else if (strcmp(opcode, "JMPIF") == 0) {
            char arg1[32], label_name[64];
            if (sscanf(lines[pc], "%*s %s %s", arg1, label_name) != 2) {
                printf("HATA (Satir %d): JMPIF komutu 2 parametre gerektirir!\n", pc + 1);
                return 1;
            }
            if (get_value(arg1) == 0) {
                for (int i = 0; i < label_count; i++) {
                    if (strcmp(labels[i].name, label_name) == 0) {
                        pc = labels[i].line_index;
                        break;
                    }
                }
                continue;
            }
        }

        pc++;
    }

    return 0;
}