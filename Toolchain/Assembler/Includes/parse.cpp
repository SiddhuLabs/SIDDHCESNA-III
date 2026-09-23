#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include "shared.h"
using namespace std;

void trimLeading_spaces(string& input) {
    input.erase(input.begin(), find_if(input.begin(), input.end(), [](unsigned char ch) {
        return !isspace(ch);
    }));
}

uint16_t hextoint16(string s){
    int16_t result = static_cast<int16_t>(std::stoi(s, nullptr, 16));    
    return result;
}

void pass1(vector<string>& code){
    int line_num = 0; // added seprate line num for better debugging
    uint16_t instr_addr = 0; 

    for(int i = 0; i < code.size(); i++){
        line_num++;
        string line_content = code[i]; // copying the entire string at once instead of char by char in previous approach

        trimLeading_spaces(line_content);

        if (line_content.empty() || line_content.rfind("//", 0) == 0) {
            continue;
        }


        if(line_content.rfind("#define", 0) == 0){
            size_t tempiterator = 7;
            string identifier, num;
            uint16_t number;
            
            while(tempiterator < line_content.size()){
                if(line_content[tempiterator] == ' '){
                    break; // basecase
                }

                if(isalnum(line_content[tempiterator]) || line_content[tempiterator] == '_'){
                    identifier += line_content[tempiterator];
                    tempiterator++;
                }
                else{
                    cerr << "expected 'identifier' at line number " << line_num << "\n";
                    break;
                }
            }

            // Clean up spaces before reading the value number
            while(tempiterator < line_content.size() && isspace(line_content[tempiterator])) {
                tempiterator++;
            }

            while(tempiterator < line_content.size()){
                if(isalnum(line_content[tempiterator])){
                    num += line_content[tempiterator];
                    tempiterator++;
                }
                else {
                    break; // stop at spaces
                }
            }

            if (!num.empty()) {
                number = hextoint16(num);

            }
        }

        // for @labels
        // lables are like block of re usable code not exactly functions but you can jump to it anytime
        // example
        // @loop LOAD 8, r1 -> the instruction below it have a address in instr memory we will set the program counter value to the value of label which will be calcualted during the assembly means in pass 1 so we will jump to that address uncoditionally
        // 
        // LOAD 1, r0
        // ADD r1, r0, r1

        else if(line_content.rfind("@", 0) == 0){
            string label_name = "";
            size_t idx = 1;

            while(idx < line_content.size() && !isspace(line_content[idx]) && line_content[idx] != '/') {
                label_name += line_content[idx];
                idx++;
            };

            if(!label_name.empty()){
                labels_lookup[label_name] = instr_addr;
            }
            
        }

        else {
            // we assume that its valid we will check if its not in pass2
            instr_addr++; 
        }
    }
}

void pass2(){

    // machine code generation day 4 
    return;
}