#ifndef SHARED_H
#define SHARED_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#define ANSI_RESET "\033[0m"
#define ANSI_RED "\033[31m"
#define ANSI_GREEN "\033[32m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_CYAN "\033[36m"

extern std::unordered_map<std::string, uint16_t> ram;
extern std::unordered_map<std::string, uint16_t> labels_lookup;
extern std::unordered_map<std::string, uint16_t> constants_lookup;
extern std::unordered_map<uint16_t, uint16_t> machine_code;
extern int label_count;

extern void pass1(std::vector<std::string>& code);
extern void pass2(std::vector<std::string>& code);

extern uint16_t nop();
extern bool is_valid_register(const std::string& name);
extern uint16_t halt();
extern uint16_t add(std::string src1, std::string src2);
extern uint16_t sub(std::string src1, std::string src2);
extern uint16_t mul(std::string src1, std::string src2);
extern uint16_t div_instr(std::string src1, std::string src2);
extern uint16_t and_instr(std::string src1, std::string src2);
extern uint16_t or_instr(std::string src1, std::string src2);
extern uint16_t xor_instr(std::string src1, std::string src2);
extern uint16_t not_instr(std::string src);
extern uint16_t bsl(std::string src, std::string amt);
extern uint16_t bsr(std::string src, std::string amt);
extern uint16_t cmp(std::string src1, std::string src2);
extern uint16_t lui(uint16_t val);
extern uint16_t lli(uint16_t val);
extern uint16_t mov(std::string dest, std::string src);
extern uint16_t ldi(std::string dest);
extern uint16_t jmp();
extern uint16_t jz();
extern uint16_t jg();
extern uint16_t js();
extern uint16_t jo();
extern uint16_t jvb();
extern uint16_t jkr();
extern uint16_t str(std::string src);
extern uint16_t load(std::string dest);
extern uint16_t getpc();
extern uint16_t push(std::string src);
extern uint16_t pop(std::string dest);
extern uint16_t call();
extern uint16_t ret();
extern uint16_t setx(std::string reg);
extern uint16_t sety(std::string reg);
extern uint16_t plot(std::string reg);

extern bool error_detected;
extern int instr_addr;

#endif