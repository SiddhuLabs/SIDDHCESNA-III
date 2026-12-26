#include <raylib.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Includes/alu.h"
#include "Includes/registers.h"
#include "Includes/Memory.h"
#include "Includes/flags.h"

const int emulation_screen_width = 256;
const int emulation_screen_height = 192;
constexpr uint64_t cpu_frequency_hz = 4'000'000;
constexpr uint64_t nanoseconds_per_second = 1'000'000'000;
constexpr uint16_t keyboard_address = 0xFFFF;

ALU global_alu;
Register program_counter;
RegisterFile global_registerfile;
RAM data_memory;
ROM instruction_memory;
Flags global_flags;
bool global_reset = false;

namespace {

bool halted = false;
uint16_t immediate_register = 0;
uint16_t draw_x = 0;
uint16_t draw_y = 0;
std::vector<Color> screen_pixels(
    emulation_screen_width * emulation_screen_height, BLACK);

uint16_t read_keyboard_state() {
    uint16_t state = 0;
    if (IsKeyDown(KEY_W)) state |= 1U << 0;
    if (IsKeyDown(KEY_A)) state |= 1U << 1;
    if (IsKeyDown(KEY_F)) state |= 1U << 2;
    if (IsKeyDown(KEY_D)) state |= 1U << 3;
    if (IsKeyDown(KEY_S)) state |= 1U << 4;
    if (IsKeyDown(KEY_UP)) state |= 1U << 5;
    if (IsKeyDown(KEY_E)) state |= 1U << 6;
    if (IsKeyDown(KEY_DOWN)) state |= 1U << 7;
    return state;
}

Register* register_at(uint8_t id) {
    Register* registers[] = {
        &global_registerfile.r0,  &global_registerfile.r1,
        &global_registerfile.r2,  &global_registerfile.r3,
        &global_registerfile.r4,  &global_registerfile.r5,
        &global_registerfile.r6,  &global_registerfile.r7,
        &global_registerfile.r8,  &global_registerfile.r9,
        &global_registerfile.r10, &global_registerfile.r11,
        &global_registerfile.r12, &global_registerfile.r13,
        &global_registerfile.r14, &global_registerfile.r15,
    };
    return id < 16 ? registers[id] : nullptr;
}

uint16_t read_register(uint8_t id) {
    return global_registerfile.read(id);
}

void write_register(uint8_t id, uint16_t value) {
    Register* reg = register_at(id);
    if (reg == nullptr) {
        std::cerr << "Invalid register ID " << static_cast<unsigned>(id) << '\n';
        halted = true;
        return;
    }

    reg->update_we(true, true);
    reg->update_value(value, true);
    reg->update_we(false, true);
}

bool parse_word(const std::string& token, uint16_t& word) {
    try {
        size_t parsed = 0;
        unsigned long value = 0;

        if (token.size() == 16 &&
            token.find_first_not_of("01") == std::string::npos) {
            value = std::stoul(token, &parsed, 2);
        } else {
            value = std::stoul(token, &parsed, 0);
        }

        if (parsed != token.size() || value > 0xFFFF) {
            return false;
        }
        word = static_cast<uint16_t>(value);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool load_program(const char* path) {
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Could not open ROM file: " << path << '\n';
        return false;
    }

    std::array<uint16_t, 65536> program{};
    size_t address = 0;
    std::string line;

    while (std::getline(input, line)) {
        std::istringstream words(line);
        std::string token;
        while (words >> token) {
            if (token == "v2.0" || token == "raw") {
                continue;
            }
            if (!token.empty() && token[0] == '#') {
                break;
            }

            uint16_t word = 0;
            if (!parse_word(token, word)) {
                std::cerr << "Invalid 16-bit instruction '" << token
                          << "' in ROM file " << path << '\n';
                return false;
            }
            if (address == program.size()) {
                std::cerr << "ROM file exceeds the 65536-word address space\n";
                return false;
            }
            program[address++] = word;
        }
    }

    if (input.bad()) {
        std::cerr << "Error reading ROM file: " << path << '\n';
        return false;
    }
    if (address == 0) {
        std::cerr << "ROM file contains no instructions: " << path << '\n';
        return false;
    }

    instruction_memory.reprogram(program.data());
    std::cout << "Loaded " << address << " instruction(s) from " << path << '\n';
    return true;
}

void update_alu_flags() {
    global_flags.Zero = global_alu.zero;
    global_flags.Greater = global_alu.greater;
    global_flags.Smaller = global_alu.smaller;
    global_flags.Overflow = global_alu.overflow;
    global_flags.Carry = global_alu.carry;
}

void execute_instruction(uint16_t instruction) {
    const uint8_t opcode = static_cast<uint8_t>(instruction >> 11);
    const uint8_t first = static_cast<uint8_t>((instruction >> 7) & 0x0F);
    const uint8_t second = static_cast<uint8_t>((instruction >> 3) & 0x0F);
    const uint8_t immediate = static_cast<uint8_t>((instruction >> 3) & 0xFF);
    uint16_t next_pc = static_cast<uint16_t>(program_counter.value + 1);

    switch (opcode) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
            global_alu.update(read_register(first), read_register(second), opcode);
            update_alu_flags();
            if (opcode != 11) {
                write_register(13, global_alu.output);
            }
            break;
        case 8:
            global_alu.update(read_register(first), 0, opcode);
            update_alu_flags();
            write_register(13, global_alu.output);
            break;
        case 12:
            immediate_register = static_cast<uint16_t>(
                (immediate_register & 0x00FF) | (static_cast<uint16_t>(immediate) << 8));
            break;
        case 13:
            immediate_register = static_cast<uint16_t>(
                (immediate_register & 0xFF00) | immediate);
            break;
        case 14:
            write_register(first, immediate_register);
            break;
        case 15:
            if (global_flags.Zero) next_pc = read_register(12);
            break;
        case 16:
            if (global_flags.Greater) next_pc = read_register(12);
            break;
        case 17:
            if (global_flags.Smaller) next_pc = read_register(12);
            break;
        case 18:
            if (global_flags.Overflow) next_pc = read_register(12);
            break;
        case 19:
            if (global_flags.Vblank) next_pc = read_register(12);
            break;
        case 20:
            data_memory.update_we(true, true);
            data_memory.update_value(read_register(first), read_register(15), true);
            data_memory.update_we(false, true);
            break;
        case 21:
            data_memory.update_re(true, true);
            write_register(first, data_memory.read_value(read_register(15)));
            data_memory.update_re(false, true);
            break;
        case 22:
            write_register(first, read_register(second));
            break;
        case 23:
            if (global_flags.KeyReady) next_pc = read_register(12);
            break;
        case 25:
            draw_x = read_register(first);
            break;
        case 26:
            draw_y = read_register(first);
            break;
        case 27:
            halted = true;
            break;
        case 28:
            next_pc = read_register(12);
            break;
        case 29:
            if (draw_x < emulation_screen_width &&
                draw_y < emulation_screen_height) {
                const size_t pixel = draw_y * emulation_screen_width + draw_x;
                screen_pixels[pixel] = read_register(first) == 0 ? BLACK : WHITE;
            }
            break;
        case 31:
            write_register(14, next_pc);
            break;
        default:
            std::cerr << "Unsupported ISA opcode " << static_cast<unsigned>(opcode)
                      << " at address " << program_counter.value << '\n';
            halted = true;
            break;
    }

    program_counter.value = next_pc;
}

void reset_emulator() {
    for (uint8_t id = 0; id < 16; ++id) {
        write_register(id, 0);
    }
    program_counter.value = 0;
    immediate_register = 0;
    draw_x = 0;
    draw_y = 0;
    global_flags.reset_flags();
    global_alu.zero = false;
    global_alu.greater = false;
    global_alu.smaller = false;
    global_alu.overflow = false;
    global_alu.carry = false;
    halted = false;
    std::fill(screen_pixels.begin(), screen_pixels.end(), BLACK);
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [hex-file]\n";
        return 1;
    }
    if (argc == 2) {
        if (!load_program(argv[1])) {
            return 1;
        }
    } else {
        std::string rom_path;
        while (true) {
            std::cout << "Enter path to .hex ROM file: " << std::flush;
            if (!std::getline(std::cin, rom_path)) {
                std::cerr << "No ROM file path provided\n";
                return 1;
            }
            if (rom_path.empty()) {
                std::cerr << "Please enter a ROM file path\n";
                continue;
            }
            if (load_program(rom_path.c_str())) {
                break;
            }
            std::cerr << "Please enter a valid ROM file path\n";
        }
    }

    const int pixel_scaling_factor = 4;
    InitWindow(emulation_screen_width * pixel_scaling_factor,
               emulation_screen_height * pixel_scaling_factor,
               "Siddhcesna - III");
    SetTargetFPS(60);

    Image screen_image = GenImageColor(
        emulation_screen_width, emulation_screen_height, BLACK);
    Texture2D screen_texture = LoadTextureFromImage(screen_image);
    UnloadImage(screen_image);

    using Clock = std::chrono::steady_clock;
    auto previous_cycle_time = Clock::now();
    uint64_t fractional_cycle_credit = 0;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_R)) {
            global_reset = true;
        }
        if (global_reset) {
            reset_emulator();
            global_reset = false;
        }
        global_flags.KeyReady = GetKeyPressed() != 0;
        const double frame_number = GetTime() * 60.0;
        const double frame_phase = frame_number - static_cast<int>(frame_number);
        global_flags.Vblank = frame_phase >= 0.9;

        const uint16_t keyboard_state = read_keyboard_state();
        const auto now = Clock::now();
        const auto elapsed_nanoseconds =
            std::chrono::duration_cast<std::chrono::nanoseconds>(
                now - previous_cycle_time).count();
        previous_cycle_time = now;

        const uint64_t cycle_credit =
            static_cast<uint64_t>(elapsed_nanoseconds) * cpu_frequency_hz +
            fractional_cycle_credit;
        const uint64_t cycles_to_run =
            cycle_credit / nanoseconds_per_second;
        fractional_cycle_credit =
            cycle_credit % nanoseconds_per_second;

        for (uint64_t cycle = 0; cycle < cycles_to_run; ++cycle) {
            data_memory.set_input(keyboard_address, keyboard_state);
            if (halted) {
                continue;
            }

            instruction_memory.update_re(true, true);
            const uint16_t instruction =
                instruction_memory.read_value(program_counter.value);
            instruction_memory.update_re(false, true);
            execute_instruction(instruction);
        }

        UpdateTexture(screen_texture, screen_pixels.data());
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureEx(screen_texture, Vector2{0, 0}, 0.0f,
                      static_cast<float>(pixel_scaling_factor), WHITE);
        EndDrawing();
    }

    UnloadTexture(screen_texture);
    CloseWindow();
    return 0;
}
