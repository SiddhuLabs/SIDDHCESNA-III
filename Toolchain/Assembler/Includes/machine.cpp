#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cctype>

#include "shared.h"

using namespace std;

unordered_map<string, uint16_t> reg_map = {
    {"r0", 0},
    {"r1", 1},
    {"r2", 2},
    {"r3", 3},
    {"r4", 4},
    {"r5", 5},
    {"r6", 6},
    {"r7", 7},
    {"r8", 8},
    {"r9", 9},
    {"r10", 10},
    {"r11", 11},
    {"r12", 12},
    {"r13", 13},
    {"r14", 14},
    {"r15", 15}
};

uint16_t register_id(string name) {
    transform(name.begin(), name.end(), name.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });

    if (name == "acc") return 13;
    if (name == "sp") return 14;
    if (name == "mar") return 15;
    if (name == "jtr") return 12;

    return reg_map[name];
}

bool is_valid_register(const string& name) {
    string normalized = name;
    transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });

    return normalized == "acc" || normalized == "sp" || normalized == "mar" ||
        normalized == "jtr" || reg_map.find(normalized) != reg_map.end();
}

// HALT -> [11011][00000000000]
uint16_t halt(){

    return (27 << 11); 

}

// NOP -> [00000][00000000000]
uint16_t nop(){

    return 0;

}

// ADD -> [00001][src1][src2][000]
uint16_t add(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (1 << 11) | (r1 << 7) | (r2 << 3);
}

// SUB -> [00010][src1][src2][000]
uint16_t sub(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (2 << 11) | (r1 << 7) | (r2 << 3);
}

// MUL -> [00011][src1][src2][000]
uint16_t mul(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (3 << 11) | (r1 << 7) | (r2 << 3);
}

// DIV -> [00100][src1][src2][000]
uint16_t div_instr(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (4 << 11) | (r1 << 7) | (r2 << 3);
}

// AND -> [00101][src1][src2][000]
uint16_t and_instr(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (5 << 11) | (r1 << 7) | (r2 << 3);
}

// OR -> [00110][src1][src2][000]
uint16_t or_instr(string src1, string src2) {
    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (6 << 11) | (r1 << 7) | (r2 << 3);
}


// XOR -> [00111][src1][src2][000]
uint16_t xor_instr(string src1, string src2) {
    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);

    return (7 << 11) | (r1 << 7) | (r2 << 3);
}

// NOT -> [01000][src][0000000]
uint16_t not_instr(string src) {

    uint16_t r = register_id(src);

    return (8 << 11) | (r << 7);
}

// BSL -> [01001][src][amt][000]
uint16_t bsl(string src, string amt) {

    uint16_t r1 = register_id(src);
    uint16_t r2 = register_id(amt);

    return (9 << 11) | (r1 << 7) | (r2 << 3);
}

// BSR -> [01010][src][amt][000]
uint16_t bsr(string src, string amt) {

    uint16_t r1 = register_id(src);
    uint16_t r2 = register_id(amt);

    return (10 << 11) | (r1 << 7) | (r2 << 3);
}

// CMP -> [01011][src1][src2][000]
uint16_t cmp(string src1, string src2) {

    uint16_t r1 = register_id(src1);
    uint16_t r2 = register_id(src2);
    
    return (11 << 11) | (r1 << 7) | (r2 << 3);
}

// LUI -> [01100][imm_8bit][000]
uint16_t lui(uint16_t val) {
    return (12 << 11) | ((val & 0xFF) << 3);
}

// LLI -> [01101][imm_8bit][000]
uint16_t lli(uint16_t val) {
    return (13 << 11) | ((val & 0xFF) << 3);
}

// MOV -> [10110][dest_id][src_id][000]
uint16_t mov(string dest, string src) {

    uint16_t dest_id = register_id(dest);
    uint16_t src_id = register_id(src);

    return (22 << 11) | (dest_id << 7) | (src_id << 3);
}

// LDI -> [01110][reg_id][0000000]
uint16_t ldi(string dest) {
    uint16_t reg_id = register_id(dest);
    return (14 << 11) | (reg_id << 7);
}

// JMP -> [11100][00000000000]

uint16_t jmp(){

    return (28 << 11);

}

// JZ -> [01111][00000000000]

uint16_t jz(){

    return (15 << 11);

}

// JG -> [10000][00000000000]

uint16_t jg(){

    return (16 << 11);

}

// JS -> [10001][00000000000]

uint16_t js(){
    
    return (17 << 11);

}

// JO -> [10010][00000000000]

uint16_t jo(){
    
    return (18 << 11);

}

// JVB -> [10011][00000000000]
uint16_t jvb(){

    return (19 << 11);

}

// JKR -> [10111][00000000000]
uint16_t jkr(){
    return (23 << 11);
}

// STR -> [10100][4-bit reg_id][0000000]
uint16_t str(string src){

    uint16_t reg_id = register_id(src);
    return (20 << 11) | ((reg_id & 0x0F) << 7);

}

// LOAD -> [10101][4-bit reg_id][0000000]
uint16_t load(string dest){

    uint16_t reg_id = register_id(dest);
    return (21 << 11) | ((reg_id & 0x0F) << 7);

}

// GETPC -> [10110][00000000000]
uint16_t getpc(){

    return (22 << 11);
    
}

// PUSH -> [10111][src_id][0000000]
uint16_t push(string src) {
    uint16_t reg_id = register_id(src);
    return (23 << 11) | ((reg_id & 0x0F) << 7);
}

// POP -> [11000][dest_id][0000000]
uint16_t pop(string dest) {
    uint16_t reg_id = register_id(dest);
    return (24 << 11) | ((reg_id & 0x0F) << 7);
}

// CALL -> [11001][00000000000]
uint16_t call() {
    return (25 << 11);
}

// RET -> [11010][00000000000]
uint16_t ret() {
    return (26 << 11);
}

// SETX -> [11001][reg_id][0000000]
uint16_t setx(string reg) {
    uint16_t reg_id = register_id(reg);
    return (25 << 11) | ((reg_id & 0x0F) << 7);
}

// SETY -> [11010][reg_id][0000000]
uint16_t sety(string reg) {
    uint16_t reg_id = register_id(reg);
    return (26 << 11) | ((reg_id & 0x0F) << 7);
}

// PLOT -> [11101][reg_id][0000000]
uint16_t plot(string reg) {
    uint16_t reg_id = register_id(reg);
    return (29 << 11) | ((reg_id & 0x0F) << 7);
}