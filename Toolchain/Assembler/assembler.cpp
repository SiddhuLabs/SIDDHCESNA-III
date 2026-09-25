#include <iostream>
#include <cstdint>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include "Includes/shared.h"
// #include "Includes/parse.h"
using namespace std;


void initial_syntax(){
    cout << "===========================================\n";
    cout << "  Welcome to SCESNA Assembler\n";
    cout << "  SIDDHCESNA-III 16-bit Processor Toolchain\n";
    cout << "  Commands:                                \n";
    cout << "  help \n";
    cout << "  assemble \n";
    cout << "  view bin \n";
    cout << "  view hex \n";
    cout << "===========================================\n";
    return;
}

vector<string> fetch_file(string filename){

    vector<string> filecontent;
    ifstream inputfile(filename);
    string current_line;
    if(!inputfile.is_open()){
        cerr << "Could not fetch the file" << endl;
    }
    
    while(getline(inputfile, current_line)){
        filecontent.push_back(current_line);
    }

    inputfile.close(); // free up memory;

    return filecontent;
}

unordered_map<string, uint16_t> ram;
unordered_map<string, uint16_t> labels_lookup;
unordered_map<uint16_t, uint16_t> machine_code;

int main(){
    
    string filename, input;
    vector<string> code;
    initial_syntax();
    while(true){

        getline(cin,input);

        if(input == "exit" || input == "quit"){
            break;
        }

        if(input == "assemble"){

            cout << "Enter the filename: " << endl;
            getline(cin, input);
            code = fetch_file(input);
            
        }

        if(input == "help"){
            initial_syntax();
        }

        
    }
    return 0;
}

