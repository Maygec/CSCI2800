#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_LABELS 1024
#define MAX_INSTRUCTIONS 1024

struct Label
{
    char *label;
    int address;
};

struct Instruction
{
    char *text;
    int is_pseudo;
};

struct Label *label_table = NULL;
int label_count = 0;

struct Instruction *instructions = NULL;
int instruction_count = 0;
int instruction_count_offsite = 0;

// Gets a register string and returns the numeric index
int get_register_number(char *reg)
{
    // Trim trailing whitespace or newline
    char *end = reg + strlen(reg) - 1;
    while (end >= reg && isspace(*end))
    {
        *end = '\0';
        end--;
    }

    // Regs table
    char *r0 = "$zero";
    char *r1 = "$at";
    char *r2 = "$v0";
    char *r3 = "$v1";
    char *r4 = "$a0";
    char *r5 = "$a1";
    char *r6 = "$a2";
    char *r7 = "$a3";
    char *r8 = "$t0";
    char *r9 = "$t1";
    char *r10 = "$t2";
    char *r11 = "$t3";
    char *r12 = "$t4";
    char *r13 = "$t5";
    char *r14 = "$t6";
    char *r15 = "$t7";
    char *r16 = "$s0";
    char *r17 = "$s1";
    char *r18 = "$s2";
    char *r19 = "$s3";
    char *r20 = "$s4";
    char *r21 = "$s5";
    char *r22 = "$s6";
    char *r23 = "$s7";
    char *r24 = "$t8";
    char *r25 = "$t9";
    char *r26 = "$k0";
    char *r27 = "$k1";
    char *r28 = "$gp";
    char *r29 = "$sp";
    char *r30 = "$fp";
    char *r31 = "$ra";

    // Table of register names
    char **regs = (char **)malloc(sizeof(char *) * 32);
    if (!regs)
        return -1;

    *(regs + 0) = r0;
    *(regs + 1) = r1;
    *(regs + 2) = r2;
    *(regs + 3) = r3;
    *(regs + 4) = r4;
    *(regs + 5) = r5;
    *(regs + 6) = r6;
    *(regs + 7) = r7;
    *(regs + 8) = r8;
    *(regs + 9) = r9;
    *(regs + 10) = r10;
    *(regs + 11) = r11;
    *(regs + 12) = r12;
    *(regs + 13) = r13;
    *(regs + 14) = r14;
    *(regs + 15) = r15;
    *(regs + 16) = r16;
    *(regs + 17) = r17;
    *(regs + 18) = r18;
    *(regs + 19) = r19;
    *(regs + 20) = r20;
    *(regs + 21) = r21;
    *(regs + 22) = r22;
    *(regs + 23) = r23;
    *(regs + 24) = r24;
    *(regs + 25) = r25;
    *(regs + 26) = r26;
    *(regs + 27) = r27;
    *(regs + 28) = r28;
    *(regs + 29) = r29;
    *(regs + 30) = r30;
    *(regs + 31) = r31;

    // Find matching register
    int result = -1;
    for (int i = 0; i < 32; i++)
    {
        if (strcmp(reg, *(regs + i)) == 0)
        {
            result = i;
            break;
        }
    }

    free(regs);
    return result;
}

// Convert integer into binary representation
void to_binary(unsigned int value, int bits, char *output)
{
    for (int i = bits - 1; i >= 0; i--)
    {
        *(output + (bits - 1 - i)) = ((value >> i) & 1) ? '1' : '0';
    }
    *(output + bits) = '\0';
}

// Search table for label and returns instruction address
int find_label_address(char *label)
{
    for (int i = 0; i < label_count; i++)
    {
        if (strcmp(label, (label_table + i)->label) == 0)
        {
            return (label_table + i)->address;
        }
    }
    return -1;
}

// Reads the file to extract info and store the labels with its address
int parse_labels(char *filename)
{
    int fd = open(filename, O_RDONLY);
    if (fd < 0)
    {
        perror("File failed to open");
        return EXIT_FAILURE;
    }

    char *buffer = (char *)malloc(MAX_LINE);
    if (!buffer)
    {
        close(fd);
        return EXIT_FAILURE;
    }

    char *file_data = NULL;
    size_t total_size = 0;
    ssize_t bytes_read;

    // Read entire file into a single string
    while ((bytes_read = read(fd, buffer, MAX_LINE)) > 0)
    {
        char *tmp = (char *)malloc(total_size + bytes_read + 1);
        if (!tmp)
        {
            free(buffer);
            free(file_data);
            close(fd);
            return EXIT_FAILURE;
        }

        if (file_data)
        {
            memcpy(tmp, file_data, total_size);
            free(file_data);
        }

        memcpy(tmp + total_size, buffer, bytes_read);
        total_size += bytes_read;
        *(tmp + total_size) = '\0';
        file_data = tmp;
    }

    free(buffer);
    close(fd);

    if (!file_data)
        return EXIT_FAILURE;

    // Parse the file_data line-by-line manually
    char *ptr = file_data;
    int address = 0;

    while (*ptr != '\0')
    {
        char *line_start = ptr;
        while (*ptr != '\n' && *ptr != '\0')
            ptr++;
        if (*ptr == '\n')
        {
            *ptr = '\0';
            ptr++;
        }

        char *trim = line_start;
        while (isspace(*trim))
            trim++;
        if (*trim == '\0')
            continue;

        char *colon = strchr(trim, ':');
        if (colon)
        {
            *colon = '\0';
            (label_table + label_count)->label = (char *)malloc(strlen(trim) + 1);
            strcpy((label_table + label_count)->label, trim);
            (label_table + label_count)->address = address;
            label_count++;
            trim = colon + 1;
            while (isspace(*trim))
                trim++;
        }

        if (*trim != '\0')
        {
            (instructions + instruction_count)->text = (char *)malloc(strlen(trim) + 1);
            strcpy((instructions + instruction_count)->text, trim);
            (instructions + instruction_count)->is_pseudo = 0;
            instruction_count++;
            address++;
        }
    }

    free(file_data);
    return 0;
}
// Goes through all instructions, translates into binary and prints it out
void emit_binary()
{
    // Temp buffers for parsing
    char *bin = (char *)malloc(33);
    char *line = (char *)malloc(MAX_LINE);
    char *opcode = (char *)malloc(16);
    char *operands = (char *)malloc(128);

    if (!bin || !line || !opcode || !operands)
    {
        free(bin);
        free(line);
        free(opcode);
        free(operands);
        perror("Memory allocation failure");
        return;
    }

    // Loop through instructions
    for (int i = 0; i < instruction_count; i++)
    {
        strcpy(line, (instructions + i)->text);

        // Remove comments
        char *comment = strchr(line, '#');
        if (comment)
            *comment = '\0';

        // Skip label only lines
        char *lbl = strchr(line, ':');
        char *mnemonic = lbl ? lbl + 1 : line;
        while (isspace(*mnemonic))
            mnemonic++;

        // Split into operand and opcode
        char *token = strtok(mnemonic, " ");
        strcpy(opcode, token);
        token = strtok(NULL, " ");
        if (token)
            strcpy(operands, token);

        int rs = 0, rt = 0, rd = 0;

        // Pseudoinstruction: move rd, rs => add rd, rs, $zero
        if (strcmp(opcode, "move") == 0)
        {
            char *rd_s = (char *)malloc(8);
            char *rs_s = (char *)malloc(8);
            if (!rd_s || !rs_s)
            {
                free(rd_s);
                free(rs_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rd_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rs_s, token);

            rd = get_register_number(rd_s);
            rs = get_register_number(rs_s);
            rt = get_register_number("$zero");

            printf("000000");
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(rd, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(32, 6, bin);
            printf("%s\n", bin);

            free(rd_s);
            free(rs_s);
            continue;
        }

        // Pseudoinstruction: subi r1, r2, imm => addi r1, r2, -imm
        if (strcmp(opcode, "subi") == 0)
        {
            char *r1 = (char *)malloc(8);
            char *r2 = (char *)malloc(8);
            int val = 0;
            if (!r1 || !r2)
            {
                free(r1);
                free(r2);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(r1, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(r2, token);
            token = strtok(NULL, ",");
            if (token)
                val = atoi(token);

            sprintf(line, "addi %s,%s,%d", r1, r2, -val);

            free((instructions + i)->text);
            (instructions + i)->text = (char *)malloc(strlen(line) + 1);
            strcpy((instructions + i)->text, line);

            free(r1);
            free(r2);
            i--;
            continue;
        }

        // Pseudoinstruction: li r1, imm
        if (strcmp(opcode, "li") == 0)
        {
            char *r1 = (char *)malloc(8);
            int val = 0;
            if (!r1)
            {
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(r1, token);
            token = strtok(NULL, ",");
            if (token)
                val = atoi(token);

            if (val >= -32768 && val <= 32767)
            {
                sprintf(line, "addi %s,$zero,%d", r1, val);
                free((instructions + i)->text);
                (instructions + i)->text = (char *)malloc(strlen(line) + 1);
                strcpy((instructions + i)->text, line);
                free(r1);
                i--;
                continue;
            }
            else
            {
                instruction_count_offsite++;
                int upper = (val >> 16) & 0xFFFF;
                int lower = val & 0xFFFF;

                printf("00111100000"); // lui opcode + rs = 0
                to_binary(1, 5, bin); //rt = $at
                printf("%s", bin);
                to_binary(upper, 16, bin);
                printf("%s\n", bin);

                printf("001101"); // ori opcode
                to_binary(1, 5, bin); // rs = $at
                printf("%s", bin);
                to_binary(get_register_number(r1), 5, bin); // rt = token
                printf("%s", bin); 
                to_binary(lower, 16, bin);
                printf("%s\n", bin);

                free(r1);
                continue;
            }
        }

        // Pseudoinstructions: bge, bgt, ble, blt
        if (strcmp(opcode, "bge") == 0 || strcmp(opcode, "bgt") == 0 ||
            strcmp(opcode, "ble") == 0 || strcmp(opcode, "blt") == 0)
        {
            char *r1 = (char *)malloc(8);
            char *r2 = (char *)malloc(8);
            char *label = (char *)malloc(64);
            if (!r1 || !r2 || !label)
            {
                free(r1);
                free(r2);
                free(label);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(r1, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(r2, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(label, token);

            int r1_num = get_register_number(r1);
            int r2_num = get_register_number(r2);
            int at_num = get_register_number("$at");
            int zero_num = get_register_number("$zero");

            int target = find_label_address(label);
            // int offset = target - (i + 2);
            int offset = target - (i + 4 - instruction_count_offsite);

            // slt $at, rX, rY with order depending on op
            printf("000000");
            if (strcmp(opcode, "blt") == 0 || strcmp(opcode, "bge") == 0)
            {
                to_binary(r1_num, 5, bin);
                printf("%s", bin);
                to_binary(r2_num, 5, bin);
                printf("%s", bin);
            }
            else
            {
                to_binary(r2_num, 5, bin);
                printf("%s", bin);
                to_binary(r1_num, 5, bin);
                printf("%s", bin);
            }
            to_binary(at_num, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(42, 6, bin);
            printf("%s\n", bin); // slt funct

            // beq/bne $at, $zero, label
            if (strcmp(opcode, "bge") == 0 || strcmp(opcode, "ble") == 0)
                printf("000100"); // beq
            else
                printf("000101"); // bne

            to_binary(at_num, 5, bin); //$at
            printf("%s", bin);
            to_binary(zero_num, 5, bin); //$zero
            printf("%s", bin);
            to_binary(offset & 0xFFFF, 16, bin); //offset value
            printf("%s\n", bin);

            free(r1);
            free(r2);
            free(label);
            continue;
        }

        // add
        if (strcmp(opcode, "add") == 0)
        {
            char *rd_s = (char *)malloc(8);
            char *rs_s = (char *)malloc(8);
            char *rt_s = (char *)malloc(8);
            if (!rd_s || !rs_s || !rt_s)
            {
                free(rd_s);
                free(rs_s);
                free(rt_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rd_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rs_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rt_s, token);

            rs = get_register_number(rs_s);
            rt = get_register_number(rt_s);
            rd = get_register_number(rd_s);

            to_binary(0, 6, bin);
            printf("%s", bin);
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(rd, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(32, 6, bin);
            printf("%s\n", bin);

            free(rd_s);
            free(rs_s);
            free(rt_s);
            continue;
        }

        // R-type: sub, and, or, nor, slt
        if (strcmp(opcode, "sub") == 0 || strcmp(opcode, "and") == 0 ||
            strcmp(opcode, "or") == 0 || strcmp(opcode, "nor") == 0 ||
            strcmp(opcode, "slt") == 0)
        {
            char *rd_s = (char *)malloc(8);
            char *rs_s = (char *)malloc(8);
            char *rt_s = (char *)malloc(8);
            if (!rd_s || !rs_s || !rt_s)
            {
                free(rd_s);
                free(rs_s);
                free(rt_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rd_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rs_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rt_s, token);

            rs = get_register_number(rs_s);
            rt = get_register_number(rt_s);
            rd = get_register_number(rd_s);

            int funct = strcmp(opcode, "sub") == 0 ? 34 : strcmp(opcode, "and") == 0 ? 36
                                                      : strcmp(opcode, "or") == 0    ? 37
                                                      : strcmp(opcode, "nor") == 0   ? 39
                                                                                     : 42;

            printf("000000");
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(rd, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(funct, 6, bin);
            printf("%s\n", bin);

            free(rd_s);
            free(rs_s);
            free(rt_s);
            continue;
        }

        // Shifts: sll, srl, sra
        if (strcmp(opcode, "sll") == 0 || strcmp(opcode, "srl") == 0 || strcmp(opcode, "sra") == 0)
        {
            char *rd_s = (char *)malloc(8);
            char *rt_s = (char *)malloc(8);
            int shamt = 0;
            if (!rd_s || !rt_s)
            {
                free(rd_s);
                free(rt_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rd_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rt_s, token);
            token = strtok(NULL, ",");
            if (token)
                shamt = atoi(token);

            rt = get_register_number(rt_s);
            rd = get_register_number(rd_s);

            int funct = strcmp(opcode, "sll") == 0 ? 0 : strcmp(opcode, "srl") == 0 ? 2
                                                                                    : 3;

            printf("000000");
            to_binary(0, 5, bin);
            printf("%s", bin); // rs = 0
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(rd, 5, bin);
            printf("%s", bin);
            to_binary(shamt, 5, bin);
            printf("%s", bin);
            to_binary(funct, 6, bin);
            printf("%s\n", bin);

            free(rd_s);
            free(rt_s);
            continue;
        }

        // mult/div
        if (strcmp(opcode, "div") == 0 || strcmp(opcode, "mult") == 0)
        {
            char *rs_s = (char *)malloc(8);
            char *rt_s = (char *)malloc(8);
            if (!rs_s || !rt_s)
            {
                free(rs_s);
                free(rt_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rs_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rt_s, token);

            rs = get_register_number(rs_s);
            rt = get_register_number(rt_s);
            int funct = strcmp(opcode, "div") == 0 ? 26 : 24;

            printf("000000");
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin); // rd
            to_binary(0, 5, bin);
            printf("%s", bin); // shamt
            to_binary(funct, 6, bin);
            printf("%s\n", bin);

            free(rs_s);
            free(rt_s);
            continue;
        }

        // mfhi/mflo
        if (strcmp(opcode, "mfhi") == 0 || strcmp(opcode, "mflo") == 0)
        {
            char *rd_s = (char *)malloc(8);
            if (!rd_s)
            {
                continue;
            }

            sscanf(operands, "%s", rd_s);
            rd = get_register_number(rd_s);
            int funct = strcmp(opcode, "mfhi") == 0 ? 16 : 18;

            printf("000000");
            to_binary(0, 5, bin);
            printf("%s", bin); // rs
            to_binary(0, 5, bin);
            printf("%s", bin); // rt
            to_binary(rd, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin); // shamt
            to_binary(funct, 6, bin);
            printf("%s\n", bin);

            free(rd_s);
            continue;
        }

        // jr
        if (strcmp(opcode, "jr") == 0)
        {
            char *rs_s = (char *)malloc(8);
            if (!rs_s)
            {
                continue;
            }

            sscanf(operands, "%s", rs_s);
            rs = get_register_number(rs_s);

            printf("000000");
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(0, 5, bin);
            printf("%s", bin);
            to_binary(8, 6, bin);
            printf("%s\n", bin);

            free(rs_s);
            continue;
        }

        // I-type: addi, andi, ori
        if (strcmp(opcode, "addi") == 0 || strcmp(opcode, "andi") == 0 || strcmp(opcode, "ori") == 0)
        {
            char *rt_s = (char *)malloc(8);
            char *rs_s = (char *)malloc(8);
            int imm_val = 0;
            if (!rt_s || !rs_s)
            {
                free(rt_s);
                free(rs_s);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rt_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(rs_s, token);
            token = strtok(NULL, ",");
            if (token)
                imm_val = atoi(token);

            rs = get_register_number(rs_s);
            rt = get_register_number(rt_s);

            int opcode_val = strcmp(opcode, "addi") == 0 ? 8 : strcmp(opcode, "andi") == 0 ? 12
                                                                                           : 13;

            to_binary(opcode_val, 6, bin);
            printf("%s", bin);
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(imm_val & 0xFFFF, 16, bin);
            printf("%s\n", bin);

            free(rt_s);
            free(rs_s);
            continue;
        }

        // lui
        if (strcmp(opcode, "lui") == 0)
        {
            char *rt_s = (char *)malloc(8);
            int imm_val = 0;
            if (!rt_s)
            {
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rt_s, token);
            token = strtok(NULL, ",");
            if (token)
                imm_val = atoi(token);

            rt = get_register_number(rt_s);

            to_binary(15, 6, bin);
            printf("%s", bin); // opcode
            to_binary(0, 5, bin);
            printf("%s", bin); // rs
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(imm_val & 0xFFFF, 16, bin);
            printf("%s\n", bin);

            free(rt_s);
            continue;
        }

        // lw/sw rt, offset(base)
        if (strcmp(opcode, "lw") == 0 || strcmp(opcode, "sw") == 0)
        {
            char *rt_s = malloc(8);
            char *base = malloc(32);
            char *offset_base = malloc(32);
            if (!rt_s || !base || !offset_base)
            {
                free(rt_s);
                free(base);
                free(offset_base);
                continue;
            }

            // Parse the rt, offset(base)"
            char *token = strtok(operands, ",");
            if (token)
                strcpy(rt_s, token);
            token = strtok(NULL, ",");
            if (token)
                strcpy(offset_base, token);

            int offset = 0;
            char *paren = strchr(offset_base, '(');
            if (paren)
            {
                *paren = '\0';
                offset = atoi(offset_base);
                char *end = strchr(paren + 1, ')');
                if (end)
                    *end = '\0';
                strcpy(base, paren + 1);
            }

            int rs = get_register_number(base);
            int rt = get_register_number(rt_s);
            int opcode_val = strcmp(opcode, "lw") == 0 ? 35 : 43;

            to_binary(opcode_val, 6, bin);
            printf("%s", bin);
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(offset & 0xFFFF, 16, bin);
            printf("%s\n", bin);

            free(rt_s);
            free(base);
            free(offset_base);
            continue;
        }

        // beq/bne rs, rt, label
        if (strcmp(opcode, "beq") == 0 || strcmp(opcode, "bne") == 0)
        {
            char *rs_s = (char *)malloc(8);
            char *rt_s = (char *)malloc(8);
            char *label = (char *)malloc(64);
            if (!rs_s || !rt_s || !label)
            {
                free(rs_s);
                free(rt_s);
                free(label);
                continue;
            }

            char *token = strtok(operands, ",");
            if (token)
                strcpy(rs_s, token);

            token = strtok(NULL, ",");
            if (token)
                strcpy(rt_s, token);

            token = strtok(NULL, ",");
            if (token)
                strcpy(label, token);

            rs = get_register_number(rs_s);
            rt = get_register_number(rt_s);

            int target = find_label_address(label);
            int offset = target - (i + 1);
            int opcode_val = strcmp(opcode, "beq") == 0 ? 4 : 5;

            to_binary(opcode_val, 6, bin);
            printf("%s", bin);
            to_binary(rs, 5, bin);
            printf("%s", bin);
            to_binary(rt, 5, bin);
            printf("%s", bin);
            to_binary(offset & 0xFFFF, 16, bin);
            printf("%s\n", bin);

            free(rs_s);
            free(rt_s);
            free(label);
            continue;
        }

        // J-type: j/jal
        if (strcmp(opcode, "j") == 0 || strcmp(opcode, "jal") == 0)
        {
            char *label = (char *)malloc(64);
            if (!label)
            {
                continue;
            }

            sscanf(operands, "%s", label);

            int target_index = find_label_address(label);
            if (target_index == -1)
            {
                fprintf(stderr, "Error: Undefined label '%s'\n", label);
                free(label);
                continue;
            }

            unsigned int address = 0x00400000 + ((unsigned int)target_index * 4U);
            unsigned int jump_field = (address >> 2) & 0x03FFFFFFU;

            int opcode_val = strcmp(opcode, "j") == 0 ? 2 : 3;
            to_binary(opcode_val, 6, bin);
            printf("%s", bin);
            to_binary(jump_field, 26, bin);
            printf("%s\n", bin);

            free(label);
            continue;
        }
    }

    free(bin);
    free(line);
    free(opcode);
    free(operands);
}

int main(int argc, char **argv)
{
    // Allocate memory for global tables
    label_table = (struct Label *)malloc(sizeof(struct Label) * MAX_LABELS);
    instructions = (struct Instruction *)malloc(sizeof(struct Instruction) * MAX_INSTRUCTIONS);
    if (!label_table || !instructions)
    {
        perror("Memory allocation failure");
        free(label_table);
        free(instructions);
        return EXIT_FAILURE;
    }

    parse_labels(*(argv + 1));
    emit_binary();
    printf("end\n");

    // Free memory
    for (int i = 0; i < label_count; i++)
    {
        free((label_table + i)->label);
    }
    for (int i = 0; i < instruction_count; i++)
    {
        free((instructions + i)->text);
    }

    free(label_table);
    free(instructions);

    return EXIT_SUCCESS;
}
