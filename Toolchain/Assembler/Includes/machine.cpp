#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>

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

// return [5-bit opcode][4-bit src1][4-bit src2][3-bit unused]`

#include <string>
#include <cstdint>
#include <unordered_map>
#include "shared.h"

using namespace std;

unordered_map<string, uint16_t> reg_map = {
    {"r0", 0},   {"r1", 1},   {"r2", 2},   {"r3", 3},
    {"r4", 4},   {"r5", 5},   {"r6", 6},   {"r7", 7},
    {"r8", 8},   {"r9", 9},   {"r10", 10}, {"r11", 11},
    {"r12", 12}, {"r13", 13}, {"r14", 14}, {"r15", 15}
};

// ADD -> [00001][src1][src2][000]
uint16_t add(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (1 << 11) | (r1 << 7) | (r2 << 3);
}

// SUB -> [00010][src1][src2][000]
uint16_t sub(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (2 << 11) | (r1 << 7) | (r2 << 3);
}

// MUL -> [00011][src1][src2][000]
uint16_t mul(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (3 << 11) | (r1 << 7) | (r2 << 3);
}

// DIV -> [00100][src1][src2][000]
uint16_t div_instr(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (4 << 11) | (r1 << 7) | (r2 << 3);
}

// AND -> [00101][src1][src2][000]
uint16_t and_instr(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (5 << 11) | (r1 << 7) | (r2 << 3);
}

// OR -> [00110][src1][src2][000]
uint16_t or_instr(string src1, string src2) {
    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (6 << 11) | (r1 << 7) | (r2 << 3);
}


// XOR -> [00111][src1][src2][000]
uint16_t xor_instr(string src1, string src2) {
    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];

    return (7 << 11) | (r1 << 7) | (r2 << 3);
}

// NOT -> [01000][src][0000000]
uint16_t not_instr(string src) {

    uint16_t r = reg_map[src];

    return (8 << 11) | (r << 7);
}

// BSL -> [01001][src][amt][000]
uint16_t bsl(string src, string amt) {

    uint16_t r1 = reg_map[src];
    uint16_t r2 = reg_map[amt];

    return (9 << 11) | (r1 << 7) | (r2 << 3);
}

// BSR -> [01010][src][amt][000]
uint16_t bsr(string src, string amt) {

    uint16_t r1 = reg_map[src];
    uint16_t r2 = reg_map[amt];

    return (10 << 11) | (r1 << 7) | (r2 << 3);
}

// CMP -> [01011][src1][src2][000]
uint16_t cmp(string src1, string src2) {

    uint16_t r1 = reg_map[src1];
    uint16_t r2 = reg_map[src2];
    
    return (11 << 11) | (r1 << 7) | (r2 << 3);
}