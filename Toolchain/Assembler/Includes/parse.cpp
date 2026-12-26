#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include "shared.h"
#include "Includes/parse.h"

using namespace std;


void trimLeading_spaces(string &input)
{
    input.erase(input.begin(), find_if(input.begin(), input.end(), [](unsigned char ch)
                                       { return !isspace(ch); }));
    input.erase(find_if(input.rbegin(), input.rend(), [](unsigned char ch)
                                       { return !isspace(ch); }).base(), input.end());
}

uint16_t hextoint16(string s)
{
    int16_t result = static_cast<int16_t>(std::stoi(s, nullptr, 16));
    return result;
}

bool parseImmediate(const string &token, uint16_t &value) {
    if (token.empty() || token[0] == '-') {
        return false;
    }

    if (token[0] == '@') {
        auto label = labels_lookup.find(token.substr(1));
        if (label == labels_lookup.end()) {
            string lowercase_name = token.substr(1);
            transform(lowercase_name.begin(), lowercase_name.end(), lowercase_name.begin(), [](unsigned char ch) {
                return static_cast<char>(tolower(ch));
            });
            label = labels_lookup.find(lowercase_name);
        }
        if (label == labels_lookup.end()) {
            return false;
        }
        value = label->second;
        return true;
    }

    auto constant = constants_lookup.find(token);
    if (constant != constants_lookup.end()) {
        value = constant->second;
        return true;
    }

    try {
        size_t parsed_length = 0;
        int base = token.size() > 2 && token[0] == '0' && (token[1] == 'x' || token[1] == 'X') ? 16 : 10;
        unsigned long parsed_value = std::stoul(token, &parsed_length, base);
        if (parsed_length != token.size() || parsed_value > 65535) {
            return false;
        }
        value = static_cast<uint16_t>(parsed_value);
        return true;
    }
    catch (const std::invalid_argument &) {
        return false;
    }
    catch (const std::out_of_range &) {
        return false;
    }
}

bool normalizeRegisterOperands(string &line, const string &opcode) {
    const size_t opcode_end = line.find_first_of(" \t");
    if (opcode_end == string::npos) {
        return false;
    }

    vector<string> operands;
    string operand;
    bool comma_seen = false;
    for (size_t i = opcode_end; i < line.size(); ++i) {
        const char ch = line[i];
        if (ch == ',') {
            if (comma_seen) {
                return false;
            }
            if (!operand.empty()) {
                operands.push_back(operand);
                operand.clear();
            }
            if (operands.size() != 1) {
                return false;
            }
            comma_seen = true;
        }
        else if (isspace(static_cast<unsigned char>(ch))) {
            if (!operand.empty()) {
                operands.push_back(operand);
                operand.clear();
            }
        }
        else {
            operand += ch;
        }
    }
    if (!operand.empty()) {
        operands.push_back(operand);
    }

    if (operands.size() != 2 ||
        !is_valid_register(operands[0]) ||
        !is_valid_register(operands[1])) {
        return false;
    }

    line = opcode + " " + operands[0] + ", " + operands[1];
    return true;
}

bool error_detected = false;
int label_count = 0;
int instr_addr = 0;

void pass1(vector<string> &code)
{
    int line_num = 0;
    ::instr_addr = 0;
    label_count = 0;
    labels_lookup.clear();
    constants_lookup.clear();

    for (size_t i = 0; i < code.size(); i++)
    {

        string line_content = code[i]; // copying the entire string at once instead of char by char in previous approach
        string normalized = line_content;
        transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char ch) {
            return static_cast<char>(toupper(ch));
        });

        trimLeading_spaces(line_content);
        transform(line_content.begin(), line_content.end(), line_content.begin(), [](unsigned char ch) {
            return static_cast<char>(ch);
        });

        if (line_content.empty() || line_content.rfind("//", 0) == 0)
        {
            continue;
        }

        if (normalized.rfind("#DEFINE", 0) == 0 &&
            (normalized.size() == 7 || isspace(static_cast<unsigned char>(normalized[7]))))
        {
            istringstream definition(line_content.substr(7));
            string identifier, value_token;
            uint16_t value;

            if (!(definition >> identifier >> value_token) ||
                identifier.empty() ||
                !(isalpha(static_cast<unsigned char>(identifier[0])) || identifier[0] == '_') ||
                !all_of(identifier.begin() + 1, identifier.end(), [](unsigned char ch) {
                    return isalnum(ch) || ch == '_';
                }) ||
                !parseImmediate(value_token, value)) {
                cerr << ANSI_RED << "invalid #define at line " << i + 1 << ANSI_RESET << '\n';
                error_detected = true;
            }
            else {
                constants_lookup[identifier] = value;
            }
        }

        // for @labels
        // lables are like block of re usable code not exactly functions but you can jump to it anytime
        // example
        // @loop LOAD 8, r1 -> the instruction below it have a address in instr memory we will set the program counter value to the value of label which will be calcualted during the assembly means in pass 1 so we will jump to that address uncoditionally
        //
        // LOAD 1, r0
        // ADD r1, r0, r1

        else if (line_content.rfind("@", 0) == 0)
        {
            string label_name = "";
            size_t idx = 1;

            while (idx < line_content.size() && !isspace(line_content[idx]) && line_content[idx] != '/')
            {
                label_name += line_content[idx];
                idx++;
            };
            // example:
            // LUI 0x00 -> instr_addr = 0; ::instr_addr++;
            // LLI 0x05 -> instr_addr = 1; ::instr_addr++;
            // LDI r0   -> instr_addr = 2; ::instr_addr++;
            // @loop -> instr_addr = 2; inst_addr++; now it points to the add instr exactly what wanted
            // ADD r0, r1

            if (!label_name.empty())
            {
                if (::instr_addr > 65535)
                {
                    cerr << ANSI_RED << "label address exceeds 16-bit range at line " << i + 1 << ANSI_RESET << '\n';
                    error_detected = true;
                }
                else
                {
                    labels_lookup[label_name] = static_cast<uint16_t>(::instr_addr);
                    label_count++;
                }
            }
        }

        else
        {
            // we assume that its valid we will check if its not in pass2
            ::instr_addr++;
        }

        line_num++;
    }

    return;
}

void pass2(vector<string> &code)
{
    int line_num = 0;
    ::instr_addr = 0;

    for (size_t i = 0; i < code.size(); i++)
    {
        line_num++;
        string line_content = code[i];
        trimLeading_spaces(line_content);
        size_t comment_start = line_content.find("//");
        if (comment_start != string::npos)
        {
            line_content.erase(comment_start);
        }
        if (line_content.empty())
        {
            continue;
        }
        transform(line_content.begin(), line_content.end(), line_content.begin(), [](unsigned char ch) {
            return static_cast<char>(toupper(ch));
        });

        const size_t opcode_end = line_content.find_first_of(" \t");
        const string opcode = line_content.substr(0, opcode_end);
        static const vector<string> two_register_opcodes = {
            "ADD", "SUB", "MUL", "DIV", "AND", "OR", "XOR",
            "BSL", "BSR", "CMP", "MOV"
        };
        if (find(two_register_opcodes.begin(), two_register_opcodes.end(), opcode) != two_register_opcodes.end() &&
            !normalizeRegisterOperands(line_content, opcode)) {
            cerr << ANSI_RED << "invalid register operands at line " << line_num << ANSI_RESET << '\n';
            error_detected = true;
            ::instr_addr++;
            continue;
        }

        // for NOP and HALT;
        if (line_content.rfind("HALT", 0) == 0)
        {
            for (size_t tempiterator = 4; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = halt();
            ::instr_addr++;
        }

        else if (line_content.rfind("NOP", 0) == 0)
        {
            for (size_t tempiterator = 3; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = nop();
            ::instr_addr++;
        }

        // ALU Based ops

        // ADD r0, r1

        else if (line_content.rfind("ADD", 0) == 0)
        {
            string src1 = "";
            string src2 = "";

            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break; // we hit a comment stop
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = add(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("SUB", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = sub(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("MUL", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = mul(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("DIV", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = div_instr(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("AND", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = and_instr(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("OR", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 2; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = or_instr(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("XOR", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = xor_instr(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("NOT", 0) == 0)
        {
            string src1 = "";

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (!isspace(ch) && ch != '/')
                {
                    src1 += ch;
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = not_instr(src1);
            ::instr_addr++;
        }

        else if (line_content.rfind("BSL", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = bsl(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("BSR", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = bsr(src1, src2);
            ::instr_addr++;
        }

        else if (line_content.rfind("CMP", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = cmp(src1, src2);
            ::instr_addr++;
        }

        // Immediate and DATA movement

        else if (line_content.rfind("LUI", 0) == 0 || line_content.rfind("LLI", 0) == 0)
        {
            const bool load_upper = line_content.rfind("LUI", 0) == 0;
            istringstream operands(line_content.substr(3));
            string immediate_token;
            string extra_operand;
            uint16_t immediate;

            if (!(operands >> immediate_token) || (operands >> extra_operand) ||
                !parseImmediate(immediate_token, immediate) ||
                (immediate_token[0] != '@' && immediate > 0xFF))
            {
                cerr << ANSI_RED << "expected one 8-bit immediate (0-255) at line " << line_num << ANSI_RESET << '\n';
                error_detected = true;
            }
            else
            {
                if (immediate_token[0] == '@') {
                    immediate = load_upper
                        ? static_cast<uint16_t>(immediate >> 8)
                        : static_cast<uint16_t>(immediate & 0xFF);
                }
                machine_code[::instr_addr] = load_upper ? lui(immediate) : lli(immediate);
            }
            ::instr_addr++;
        }
        else if (line_content.rfind("LDI", 0) == 0)
        {
            istringstream operands(line_content.substr(3));
            string dest;
            string extra_operand;

            if (!(operands >> dest) || (operands >> extra_operand) || !is_valid_register(dest))
            {
                cerr << ANSI_RED << "expected one destination register at line " << line_num << ANSI_RESET << '\n';
                error_detected = true;
            }
            else
            {
                machine_code[::instr_addr] = ldi(dest);
            }
            ::instr_addr++;
        }
        else if (line_content.rfind("LRI", 0) == 0)
        {
            cerr << ANSI_RED << "LRI is no longer supported; use LUI, LLI, and LDI at line " << line_num << ANSI_RESET << '\n';
            error_detected = true;
            ::instr_addr++;
        }

        else if (line_content.rfind("MOV", 0) == 0)
        {
            string src1 = "";
            string src2 = "";
            bool reading_second = false;

            for (int i = 3; i < line_content.size(); i++)
            {
                char ch = line_content[i];

                if (ch == ',')
                {
                    reading_second = true;
                    continue;
                }

                if (!isspace(ch) && ch != '/')
                {
                    if (!reading_second)
                    {
                        src1 += ch;
                    }
                    else
                    {
                        src2 += ch;
                    }
                }

                else if (ch == '/')
                {
                    break;
                }

                else if (!isspace(ch))
                {
                    cerr << ANSI_RED << "unexpected error at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = mov(src1, src2);
            ::instr_addr++;
        }

        // for control flow and branching

        else if (line_content.rfind("JMP", 0) == 0)
        {
            for (size_t tempiterator = 3; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            line_num++;
            machine_code[::instr_addr] = jmp();
            ::instr_addr++;
        }

        else if (line_content.rfind("JZ", 0) == 0)
        {
            for (size_t tempiterator = 2; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = jz();
            ::instr_addr++;
        }

        else if (line_content.rfind("JG", 0) == 0)
        {
            for (size_t tempiterator = 2; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            line_num++;
            machine_code[::instr_addr] = jg();
            ::instr_addr++;
        }

        else if (line_content.rfind("JS", 0) == 0)
        {
            for (size_t tempiterator = 2; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            line_num++;
            machine_code[::instr_addr] = js();
            ::instr_addr++;
        }

        else if (line_content.rfind("JO", 0) == 0)
        {
            for (size_t tempiterator = 2; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            line_num++;
            machine_code[::instr_addr] = jo();
            ::instr_addr++;
        }

        else if (line_content.rfind("JVB", 0) == 0)
        {
            for (size_t tempiterator = 3; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            line_num++;
            machine_code[::instr_addr] = jvb();
            ::instr_addr++;
        }

        else if (line_content.rfind("JKR", 0) == 0)
        {
            for (size_t tempiterator = 3; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = jkr();
            ::instr_addr++;
        }

        else if (line_content.rfind("PUSH", 0) == 0)
        {
            size_t i = 4;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string src_reg = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                src_reg += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = push(src_reg);
            ::instr_addr++;
        }

        else if (line_content.rfind("POP", 0) == 0)
        {
            size_t i = 3;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string dest_reg = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                dest_reg += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = pop(dest_reg);
            ::instr_addr++;
        }

        else if (line_content.rfind("CALL", 0) == 0)
        {
            for (size_t tempiterator = 4; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = call();
            ::instr_addr++;
        }

        else if (line_content.rfind("RET", 0) == 0)
        {
            for (size_t tempiterator = 3; tempiterator < line_content.size(); tempiterator++)
            {
                if (line_content[tempiterator] != ' ' && line_content[tempiterator] != '\t')
                {
                    cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                    error_detected = true;
                }
            }

            machine_code[::instr_addr] = ret();
            ::instr_addr++;
        }

        else if (line_content.rfind("SETX", 0) == 0)
        {
            size_t i = 4;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string reg_name = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                reg_name += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = setx(reg_name);
            ::instr_addr++;
        }

        else if (line_content.rfind("SETY", 0) == 0)
        {
            size_t i = 4;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string reg_name = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                reg_name += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = sety(reg_name);
            ::instr_addr++;
        }

        else if (line_content.rfind("PLOT", 0) == 0)
        {
            size_t i = 4;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string reg_name = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                reg_name += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = plot(reg_name);
            ::instr_addr++;
        }

        // for memory related operations

        else if (line_content.rfind("STR ", 0) == 0 || line_content == "STR")
        {
            size_t i = 3;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string src_reg = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                src_reg += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = str(src_reg);
            ::instr_addr++;
        }

        else if (line_content.rfind("LOAD ", 0) == 0 || line_content == "LOAD")
        {
            size_t i = 4;
            while (i < line_content.size() && (line_content[i] == ' ' || line_content[i] == '\t'))
                i++;
            string dest_reg = "";
            while (i < line_content.size() && line_content[i] != ' ' && line_content[i] != '\t' && line_content[i] != '/')
            {
                dest_reg += line_content[i];
                i++;
            }

            machine_code[::instr_addr] = load(dest_reg);
            ::instr_addr++;
        }

        // GETPC
        else if (opcode == "GETPC")
        {
            if (line_content.size() != 5)
            {
                cerr << ANSI_RED << "unexpected argument at line " << line_num << ANSI_RESET << '\n';
                error_detected = true;
            }

            machine_code[::instr_addr] = getpc();
            ::instr_addr++;
        }

        line_num += 1;
    }

    return;
}

// done
