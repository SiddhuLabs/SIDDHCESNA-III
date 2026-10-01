#ifndef  SHARED_H
#define SHARED_H

#include <string>
#include <unordered_map>
#include <cstdint>

extern unordered_map<string, uint16_t> ram;
extern unordered_map<string, uint16_t> labels_lookup;
extern unordered_map<uint16_t, uint16_t> machine_code;

extern void pass1(vector<string>& code);
extern void pass2(vector<string>& code);

extern uint16_t nop();
extern uint16_t halt();
extern uint16_t add(string src1, string src2);
extern uint16_t sub(string src1, string src2);
extern uint16_t mul(string src1, string src2);
extern uint16_t div_instr(string src1, string src2);
extern uint16_t and_instr(string src1, string src2);
extern uint16_t or_instr(string src1, string src2);
extern uint16_t xor_instr(string src1, string src2);
extern uint16_t not_instr(string src);
extern uint16_t bsl(string src, string amt);
extern uint16_t bsr(string src, string amt);
extern uint16_t cmp(string src1, string src2);
extern uint16_t lui(string dest, uint16_t val);
extern uint16_t lli(string dest, uint16_t val);
extern uint16_t mov(string dest, string src);
extern uint16_t lri(string dest, uint16_t val);
extern uint16_t jmp();
extern uint16_t jg();
extern uint16_t js();
extern uint16_t jo();
extern uint16_t jvb();
extern uint16_t str(string src);
extern uint16_t load(string dest);
extern uint16_t getpc();



extern bool error_detected = false;
extern uint16_t instr_addr;

#endif