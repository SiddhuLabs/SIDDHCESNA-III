#include <iostream>
#include <cstdint>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include "Includes/shared.h"
// #include "Includes/parse.h"
using namespace std;

void pass1(vector<string> &code);
void pass2(vector<string> &code);
extern bool error_detected;
extern int instr_addr;

void initial_syntax()
{
    cout << ANSI_CYAN << "===========================================\n"
         << ANSI_RESET;
    cout << ANSI_GREEN << "  Welcome to SCESNA Assembler\n"
         << ANSI_RESET;
    cout << ANSI_YELLOW << "  SIDDHCESNA-III 16-bit Processor Toolchain\n"
         << ANSI_RESET;
    cout << ANSI_CYAN << "  Commands:                                \n"
         << ANSI_RESET;
    cout << "  " << ANSI_GREEN << "help" << ANSI_RESET << "\n";
    cout << "  " << ANSI_GREEN << "assemble [filename.asm]" << ANSI_RESET << "\n";
    cout << "  " << ANSI_GREEN << "view <bin|hex|label>" << ANSI_RESET << "\n";
    cout << "  " << ANSI_GREEN << "exit / quit" << ANSI_RESET << "\n";
    cout << ANSI_CYAN << "===========================================\n"
         << ANSI_RESET;
    return;
}

bool fetch_file(const string &filename, vector<string> &filecontent)
{
    filesystem::path requested_path(filename);
    if (requested_path.extension().empty())
    {
        requested_path += ".asm";
    }
    ifstream inputfile(requested_path);
    filesystem::path resolved_path = requested_path;

    if (!inputfile.is_open())
    {
        resolved_path = filesystem::path("Includes") / requested_path.filename();
        inputfile.clear();
        inputfile.open(resolved_path);
    }

    string current_line;
    if (!inputfile.is_open())
    {
        cerr << ANSI_RED << "Could not open file: " << filename;
        if (resolved_path != requested_path)
        {
            cerr << " (also tried " << resolved_path.string() << ")";
        }
        cerr << ANSI_RESET << endl;
        return false;
    }

    filecontent.clear();
    while (getline(inputfile, current_line))
    {
        filecontent.push_back(current_line);
    }

    if (inputfile.bad())
    {
        cerr << ANSI_RED << "Error reading file: " << resolved_path.string() << ANSI_RESET << endl;
        filecontent.clear();
        return false;
    }

    return true;
}

string uint16tobin(uint16_t value)
{
    string binaryString = "";
    for (int i = 15; i >= 0; --i)
    {
        binaryString += ((value >> i) & 1) ? '1' : '0';
    }
    return binaryString;
}

string uint16ToHex(uint16_t value)
{
    stringstream ss;
    ss << "0x" << setfill('0') << setw(4) << hex << uppercase << value;
    return ss.str();
}

unordered_map<string, uint16_t> ram;
unordered_map<string, uint16_t> labels_lookup;
unordered_map<string, uint16_t> constants_lookup;
unordered_map<uint16_t, uint16_t> machine_code;

int main()
{
    string input;
    bool is_assembled = false;
    vector<string> code;

    initial_syntax();

    while (true)
    {
        if (!getline(cin, input))
        {
            break;
        }

        istringstream command_stream(input);
        string command;
        string argument;
        command_stream >> command;
        getline(command_stream, argument);
        argument.erase(argument.begin(), find_if(argument.begin(), argument.end(), [](unsigned char ch)
                                                 { return !isspace(ch); }));
        argument.erase(find_if(argument.rbegin(), argument.rend(), [](unsigned char ch)
                               { return !isspace(ch); })
                           .base(),
                       argument.end());
        transform(command.begin(), command.end(), command.begin(), [](unsigned char ch)
                  { return static_cast<char>(tolower(ch)); });
        if (command.empty())
        {
            continue;
        }

        if (command == "exit" || command == "quit")
        {
            if (!argument.empty())
            {
                cout << ANSI_RED << "Usage: exit" << ANSI_RESET << '\n';
            }
            else
            {
                break;
            }
        }
        else if (command == "assemble")
        {
            if (argument.empty())
            {
                cout << ANSI_CYAN << "Enter the filename: " << ANSI_RESET << endl;
                if (!getline(cin, argument))
                {
                    break;
                }
                argument.erase(argument.begin(), find_if(argument.begin(), argument.end(), [](unsigned char ch)
                                                         { return !isspace(ch); }));
                argument.erase(find_if(argument.rbegin(), argument.rend(), [](unsigned char ch)
                                       { return !isspace(ch); })
                                   .base(),
                               argument.end());
            }

            code.clear();
            if (!fetch_file(argument, code))
            {
                is_assembled = false;
                continue;
            }

            error_detected = false;
            ram.clear();
            labels_lookup.clear();
            constants_lookup.clear();
            machine_code.clear();
            instr_addr = 0;

            pass1(code);
            pass2(code);

            if (!error_detected)
            {
                cout << ANSI_GREEN << "assembly successful!" << ANSI_RESET << '\n';
                is_assembled = true;
            }
            else
            {
                is_assembled = false;
            }
        }
        else if (command == "help")
        {
            if (!argument.empty())
            {
                cout << ANSI_RED << "Usage: help" << ANSI_RESET << '\n';
                continue;
            }
            initial_syntax();
        }
        else if (command == "view")
        {
            transform(argument.begin(), argument.end(), argument.begin(), [](unsigned char ch)
                      { return static_cast<char>(tolower(ch)); });
            if (argument != "bin" && argument != "hex" && argument != "label")
            {
                cout << ANSI_RED << "Usage: view <bin|hex|label>" << ANSI_RESET << '\n';
            }
            else if (!is_assembled)
            {
                cout << ANSI_YELLOW << "Assemble a file before viewing output." << ANSI_RESET << '\n';
            }
            else if (argument == "bin")
            {
                for (int i = 0; i < instr_addr; i++)
                {
                    cout << ANSI_GREEN << uint16tobin(machine_code[i]) << ANSI_RESET << endl;
                }
            }
            else if (argument == "label")
            {
                for (auto &pair : labels_lookup)
                {
                    cout << ANSI_CYAN << pair.first << " -> " << pair.second << ANSI_RESET << endl;
                }
            }
            else if (argument == "hex")
            {
                for (int i = 0; i < instr_addr; i++)
                {
                    cout << ANSI_GREEN << uint16ToHex(machine_code[i]) << ANSI_RESET << endl;
                }
            }
        }
        else
        {
            cout << ANSI_YELLOW << "Invalid command! Type 'help' for available commands." << ANSI_RESET << '\n';
        }
    }

    return 0;
}
