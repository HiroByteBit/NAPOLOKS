#include "codegen.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interpreter.h"
#include "symboltable.h"

// Configuration
#define MAX_STRINGS 100
#define MAX_NAME_LEN 64
#define MAX_SYMBOLS 100

// String table for string literals
typedef struct {
    char* label;
    char* value;
    int used;  // Track if already written to .data
} StringEntry;

// Symbol offset tracking
typedef struct {
    char* name;
    int offset;
    int size;  // size in bytes
} SymbolOffset;

static StringEntry string_table[MAX_STRINGS];
static int string_count = 0;
static int string_label_counter = 0;

static SymbolOffset symbol_offsets[MAX_SYMBOLS];
static int symbol_count = 0;
static int current_offset = 0;

// File output
static FILE* fout;
static int data_section_written = 0;
static int code_section_written = 0;

// I-type opcodes
#define OP_DADDIU 0x19  // daddiu rt, rs, immediate
#define OP_LD 0x37      // 64-bit load doubleword
#define OP_SD 0x3F      // 64-bit store doubleword

// R-type function codes
#define FUNCT_DADDU 0x2D
#define FUNCT_DSUBU 0x2F
#define FUNCT_DMULT 0x1C
#define FUNCT_DDIV 0x1E
#define FUNCT_MFHI 0x10
#define FUNCT_MFLO 0x12
#define FUNCT_SYSCALL 0x0C

// ============= Helper Functions =============

// Get or create label for a string literal
static char* get_string_label(const char* str) {
    // Check if string already exists
    for (int i = 0; i < string_count; i++) {
        if (strcmp(string_table[i].value, str) == 0) {
            return string_table[i].label;
        }
    }

    // Create new string entry
    if (string_count >= MAX_STRINGS) {
        return NULL;
    }

    string_table[string_count].value = strdup(str);
    char* label = malloc(20);

    // Check if it's one of the special format strings
    if (strcmp(str, "\n") == 0) {
        sprintf(label, "newline");
    } else if (strcmp(str, "%d") == 0) {
        sprintf(label, "format_int");
    } else if (strcmp(str, "%s") == 0) {
        sprintf(label, "format_str");
    } else {
        sprintf(label, "str%d", string_label_counter++);
    }

    string_table[string_count].label = label;
    string_table[string_count].used = 0;

    string_count++;
    return label;
}

// Mark string as written to .data
static void mark_string_written(const char* label) {
    for (int i = 0; i < string_count; i++) {
        if (strcmp(string_table[i].label, label) == 0) {
            string_table[i].used = 1;
            break;
        }
    }
}

// Get offset for a symbol
static int get_symbol_offset(const char* name) {
    for (int i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_offsets[i].name, name) == 0) {
            return symbol_offsets[i].offset;
        }
    }
    return 0;  // Not found
}

// Add a symbol to offset table
static void add_symbol_offset(const char* name, int offset, int size) {
    if (symbol_count >= MAX_SYMBOLS)
        return;

    // Check if symbol already exists
    for (int i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_offsets[i].name, name) == 0) {
            return;  // Already exists
        }
    }

    symbol_offsets[symbol_count].name = strdup(name);
    symbol_offsets[symbol_count].offset = offset;
    symbol_offsets[symbol_count].size = size;
    symbol_count++;
}

// ============= Instruction Encoding =============

// R-type instruction: opcode rs rt rd shamt funct
static uint32_t encode_r_type(uint8_t rs, uint8_t rt, uint8_t rd, uint8_t shamt, uint8_t funct) {
    return (0 << 26) | (rs << 21) | (rt << 16) | (rd << 11) | (shamt << 6) | funct;
}

// I-type instruction: opcode rs rt immediate
static uint32_t encode_i_type(uint8_t opcode, uint8_t rs, uint8_t rt, int16_t imm) {
    return (opcode << 26) | (rs << 21) | (rt << 16) | ((uint16_t)imm & 0xFFFF);
}

// Print instruction with binary and hex as comment
static void print_instruction(const char* asm_str, uint32_t code, const char* comment) {
    fprintf(fout, "%-30s", asm_str);

    // Create binary string
    char binary[40];
    int pos = 0;
    for (int i = 31; i >= 0; i--) {
        binary[pos++] = (code & (1U << i)) ? '1' : '0';
        if (i % 8 == 0 && i > 0) {
            binary[pos++] = '_';
        }
    }
    binary[pos] = '\0';

    // Print as comment
    fprintf(fout, "; %s 0x%08X", binary, code);
    if (comment && strlen(comment) > 0) {
        fprintf(fout, " ; %s", comment);
    }
    fprintf(fout, "\n");
}

// ============= Assembly Generation Helpers =============

// Write data section header once
static void write_data_section_header() {
    if (!data_section_written) {
        fprintf(fout, ".data\n");
        data_section_written = 1;
    }
}

// Write code section header once
static void write_code_section_header() {
    if (!code_section_written) {
        fprintf(fout, "\n.code\n");
        code_section_written = 1;
    }
}

// Add format strings to data section
static void add_format_strings() {
    write_data_section_header();

    // Add newline
    fprintf(fout, "newline: .asciiz \"\\n\"\n");
    get_string_label("\n");
    mark_string_written("newline");
    add_symbol_offset("newline", current_offset, 2);
    current_offset += 2;  // "\n" + null terminator

    // Add format_int
    fprintf(fout, "format_int: .asciiz \"%%d\"\n");
    get_string_label("%d");
    mark_string_written("format_int");
    add_symbol_offset("format_int", current_offset, 3);
    current_offset += 3;  // "%d" + null terminator

    // Add format_str
    fprintf(fout, "format_str: .asciiz \"%%s\"\n");
    get_string_label("%s");
    mark_string_written("format_str");
    add_symbol_offset("format_str", current_offset, 3);
    current_offset += 3;  // "%s" + null terminator
}

// Load immediate value into register
static void gen_load_immediate(int reg, int value, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "daddiu r%d, r0, %d", reg, value);
    uint32_t code = encode_i_type(OP_DADDIU, 0, reg, value);
    print_instruction(asm_str, code, comment);
}

// Load variable from memory
static void gen_load_variable(int reg, const char* name, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    int offset = get_symbol_offset(name);
    sprintf(asm_str, "ld r%d, %s(r0)", reg, name);         // Assembly uses label
    uint32_t code = encode_i_type(OP_LD, 0, reg, offset);  // Binary uses offset
    print_instruction(asm_str, code, comment);
}

// Store variable to memory
static void gen_store_variable(int reg, const char* name, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    int offset = get_symbol_offset(name);
    sprintf(asm_str, "sd r%d, %s(r0)", reg, name);         // Assembly uses label
    uint32_t code = encode_i_type(OP_SD, 0, reg, offset);  // Binary uses offset
    print_instruction(asm_str, code, comment);
}

// Addition instruction
static void gen_add(int rd, int rs, int rt, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "daddu r%d, r%d, r%d", rd, rs, rt);
    uint32_t code = encode_r_type(rs, rt, rd, 0, FUNCT_DADDU);
    print_instruction(asm_str, code, comment);
}

// Subtraction instruction
static void gen_sub(int rd, int rs, int rt, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "dsubu r%d, r%d, r%d", rd, rs, rt);
    uint32_t code = encode_r_type(rs, rt, rd, 0, FUNCT_DSUBU);
    print_instruction(asm_str, code, comment);
}

// Move register
static void gen_move(int rd, int rs, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "daddu r%d, r%d, r0", rd, rs);
    uint32_t code = encode_r_type(rs, 0, rd, 0, FUNCT_DADDU);
    print_instruction(asm_str, code, comment);
}

// Load string literal address
static void gen_load_string_addr(const char* label, int reg, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    int offset = get_symbol_offset(label);
    sprintf(asm_str, "daddiu r%d, r0, %s", reg, label);        // Assembly uses label
    uint32_t code = encode_i_type(OP_DADDIU, 0, reg, offset);  // Binary uses offset
    print_instruction(asm_str, code, comment);
}

// Multiplication instruction (simplified)
static void gen_mul(int rd, int rs, int rt, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "dmult r%d, r%d", rs, rt);
    uint32_t code = encode_r_type(rs, rt, 0, 0, FUNCT_DMULT);
    print_instruction(asm_str, code, comment);

    sprintf(asm_str, "mflo r%d", rd);
    code = encode_r_type(0, 0, rd, 0, FUNCT_MFLO);
    print_instruction(asm_str, code, "get multiplication result");
}

// Division instruction (simplified)
static void gen_div(int rd, int rs, int rt, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "ddiv r%d, r%d", rs, rt);
    uint32_t code = encode_r_type(rs, rt, 0, 0, FUNCT_DDIV);
    print_instruction(asm_str, code, comment);

    sprintf(asm_str, "mflo r%d", rd);
    code = encode_r_type(0, 0, rd, 0, FUNCT_MFLO);
    print_instruction(asm_str, code, "get division result");
}

// Syscall instruction
static void gen_syscall(int code_num, const char* comment) {
    write_code_section_header();
    char asm_str[50];
    sprintf(asm_str, "syscall %d", code_num);
    uint32_t code = encode_r_type(0, 0, 0, code_num, FUNCT_SYSCALL);
    print_instruction(asm_str, code, comment);
}

// ============= Expression Code Generation =============

// Generate code for an expression (result in r4)
static void gen_expression(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case 'N':  // Number literal
            gen_load_immediate(4, n->value, "load immediate");
            break;

        case 'I':  // Variable reference
            gen_load_variable(4, n->name, "load variable");
            break;

        case '+': {  // Addition
            // Evaluate left into r4
            gen_expression(n->left);
            // Save left result in r5
            gen_move(5, 4, "save left result");
            // Evaluate right into r4
            gen_expression(n->right);
            // Add: r4 = r5 + r4
            gen_add(4, 5, 4, "addition");
            break;
        }

        case '-': {  // Subtraction
            // Evaluate left into r4
            gen_expression(n->left);
            // Save left result in r5
            gen_move(5, 4, "save left result");
            // Evaluate right into r4
            gen_expression(n->right);
            // Subtract: r4 = r5 - r4
            gen_sub(4, 5, 4, "subtraction");
            break;
        }

        case '*': {  // Multiplication
            // Evaluate left into r4
            gen_expression(n->left);
            // Save left result in r5
            gen_move(5, 4, "save left result");
            // Evaluate right into r4
            gen_expression(n->right);
            // Multiply: r4 = r5 * r4
            gen_mul(4, 5, 4, "multiplication");
            break;
        }

        case '/': {  // Division
            // Evaluate left into r4
            gen_expression(n->left);
            // Save left result in r5
            gen_move(5, 4, "save left result");
            // Evaluate right into r4
            gen_expression(n->right);
            // Divide: r4 = r5 / r4
            gen_div(4, 5, 4, "division");
            break;
        }

        case '~': {  // Unary minus
            gen_expression(n->left);
            // Negate: 0 - r4
            gen_sub(4, 0, 4, "unary minus");
            break;
        }

        default:
            break;
    }
}

// ============= Statement Code Generation =============

// Collect declarations (for data section)
static void collect_declarations(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case ';':
            collect_declarations(n->left);
            collect_declarations(n->right);
            break;

        case 'D': {
            VarType type = (n->left->nodetype == 'i') ? TYPE_INT : TYPE_STR;
            Node* list = n->mid;

            while (list) {
                Node* decl = (list->nodetype == ',') ? list->left : list;

                if (decl->nodetype == 'A' || decl->nodetype == 'I') {
                    char* name;
                    if (decl->nodetype == 'A') {
                        name = decl->left->name;
                    } else {
                        name = decl->name;
                    }

                    write_data_section_header();
                    if (type == TYPE_INT) {
                        fprintf(fout, "%s: .word 0\n", name);
                        add_symbol_offset(name, current_offset, 8);
                        current_offset += 8;  // 8 bytes for .word
                    } else {
                        fprintf(fout, "%s: .space 8\n", name);
                        add_symbol_offset(name, current_offset, 8);
                        current_offset += 8;  // 8 bytes for pointer

                        // If there's a string literal
                        if (decl->nodetype == 'A' && decl->mid->nodetype == 'S') {
                            char* label = get_string_label(decl->mid->name);
                            fprintf(fout, "%s: .asciiz \"%s\"\n", label, decl->mid->name);
                            mark_string_written(label);
                            add_symbol_offset(label, current_offset, strlen(decl->mid->name) + 1);
                            current_offset += strlen(decl->mid->name) + 1;
                        }
                    }
                }

                list = (list->nodetype == ',') ? list->right : NULL;
            }
            break;
        }

        default:
            break;
    }
}

// Generate code for declaration (only initialization part)
static void gen_declaration(Node* n) {
    if (!n || n->nodetype != 'D')
        return;

    VarType type = (n->left->nodetype == 'i') ? TYPE_INT : TYPE_STR;
    Node* list = n->mid;

    while (list) {
        Node* decl = (list->nodetype == ',') ? list->left : list;

        if (decl->nodetype == 'A') {
            // Declaration with initialization
            char* name = decl->left->name;

            if (type == TYPE_INT) {
                // Generate initialization code
                gen_expression(decl->mid);
                gen_store_variable(4, name, "store initialized int");
            } else if (type == TYPE_STR && decl->mid->nodetype == 'S') {
                // String initialization
                char* str_label = get_string_label(decl->mid->name);
                gen_load_string_addr(str_label, 4, "load string address");
                gen_store_variable(4, name, "store string pointer");
            }
        }

        list = (list->nodetype == ',') ? list->right : NULL;
    }
}

// Generate code for assignment
static void gen_assignment(Node* n) {
    if (!n || n->nodetype != 'A')
        return;

    char* name = n->left->name;
    gen_expression(n->mid);
    gen_store_variable(4, name, "store assignment result");
}

// Generate code for output statement
static void gen_output(Node* n) {
    if (!n || n->nodetype != 'O')
        return;

    Node* args = n->left;
    while (args) {
        Node* arg = (args->nodetype == ',') ? args->left : args;

        switch (arg->nodetype) {
            case 'N': {  // Integer constant
                // Load format string into r4
                gen_load_string_addr("format_int", 4, "format string for printf");
                // Load constant into r5 (argument for printf)
                gen_load_immediate(5, arg->value, "load int constant");
                gen_syscall(5, "printf integer");
                break;
            }

            case 'S': {  // String literal
                char* label = get_string_label(arg->name);
                // Load format string into r4
                gen_load_string_addr("format_str", 4, "format string for printf");
                // Load string address into r5
                gen_load_string_addr(label, 5, "load string address");
                gen_syscall(5, "printf string");
                break;
            }

            case 'I': {  // Variable
                // Check if it's a string variable
                int is_string = 0;
                Var* v = find_var(arg->name);
                if (v && v->type == TYPE_STR) {
                    is_string = 1;
                }

                if (is_string) {
                    // String variable
                    gen_load_string_addr("format_str", 4, "format string for printf");
                    gen_load_variable(5, arg->name, "load string variable address");
                } else {
                    // Integer variable
                    gen_load_string_addr("format_int", 4, "format string for printf");
                    gen_load_variable(5, arg->name, "load int variable");
                }
                gen_syscall(5, is_string ? "printf string variable" : "printf int variable");
                break;
            }

            default: {  // Expression
                // FIRST evaluate the expression into r4
                gen_expression(arg);
                // Save result in r6 temporarily
                gen_move(6, 4, "save expression result");
                // Load format string into r4
                gen_load_string_addr("format_int", 4, "format string for printf");
                // Move result from r6 to r5 (argument for printf)
                gen_move(5, 6, "move expression result to argument");
                gen_syscall(5, "printf expression");
                break;
            }
        }

        // Print newline after each output item
        gen_load_string_addr("newline", 4, "newline string");
        gen_syscall(5, "printf newline");

        args = (args->nodetype == ',') ? args->right : NULL;
    }
}

// Generate code for a statement
static void gen_statement(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case ';':
            gen_statement(n->left);
            gen_statement(n->right);
            break;

        case 'D':
            gen_declaration(n);
            break;

        case 'A':
            gen_assignment(n);
            break;

        case 'O':
            gen_output(n);
            break;

        default:
            // Expression statement - evaluate and discard result
            gen_expression(n);
            break;
    }
}

// ============= Public Interface =============

void codegen_init(const char* filename) {
    fout = fopen(filename, "w");
    if (!fout) {
        perror(filename);
        exit(1);
    }

    // Initialize tables
    string_count = 0;
    string_label_counter = 0;
    symbol_count = 0;
    current_offset = 0;
    data_section_written = 0;
    code_section_written = 0;
}

void codegen(Node* n) {
    if (!n)
        return;

    // First pass: collect all declarations for data section
    collect_declarations(n);

    // Add format strings
    add_format_strings();

    // Write any remaining string literals (from output statements)
    for (int i = 0; i < string_count; i++) {
        if (!string_table[i].used) {
            write_data_section_header();

            // Skip format strings that were already added
            if (strcmp(string_table[i].label, "newline") == 0 ||
                strcmp(string_table[i].label, "format_int") == 0 ||
                strcmp(string_table[i].label, "format_str") == 0) {
                continue;
            }

            fprintf(fout, "%s: .asciiz \"%s\"\n", string_table[i].label, string_table[i].value);

            // Add to symbol table with offset
            add_symbol_offset(string_table[i].label, current_offset, strlen(string_table[i].value) + 1);
            current_offset += strlen(string_table[i].value) + 1;

            string_table[i].used = 1;
        }
    }

    // Second pass: generate code
    gen_statement(n);
}

void codegen_finish() {
    if (fout) {
        // Cleanup
        for (int i = 0; i < string_count; i++) {
            free(string_table[i].value);
            free(string_table[i].label);
        }
        for (int i = 0; i < symbol_count; i++) {
            // Only free if it's not a static string
            if (strcmp(symbol_offsets[i].name, "newline") != 0 &&
                strcmp(symbol_offsets[i].name, "format_int") != 0 &&
                strcmp(symbol_offsets[i].name, "format_str") != 0) {
                free(symbol_offsets[i].name);
            }
        }

        fclose(fout);
    }
}