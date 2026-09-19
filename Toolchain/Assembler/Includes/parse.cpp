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
    int line_num = 0;
    string line_content;
    for(int i = 0; i < code.size(); i++){
        line_num++;
        for(int j = 0; j < code[i].size(); j++){
            line_content += code[i][j];
        }

        trimLeading_spaces(line_content);

        // for #define

        if(line_content.rfind("#define", 0) == 0){
            size_t tempiterator  = 7;
            string identifier, num;
            uint16_t number;
            while(tempiterator < line_content.size()){
                if(line_content[tempiterator] == ' '){
                    break; // basecase
                }

                if(isalnum(line_content[tempiterator])){
                    identifier += line_content[tempiterator];
                    tempiterator++;
                }

                else{
                    cerr << "expected 'identifier' at line number" << line_num << "\n";
                }

            }

            tempiterator = 7 + identifier.size() + 1;
            while(tempiterator < line_content.size()){
                if(isalnum(line_content[tempiterator])){
                    num += line_content[tempiterator];
                    tempiterator++;
                }

                else {
                    cerr << "expected 'hex' at line number" << line_num << "\n";
                }
            }

            number = hextoint16(num);
            ram[identifier] = num;
        
        }

        // for @labels
        
    }

    return;
}

void pass2(){
    return;
}