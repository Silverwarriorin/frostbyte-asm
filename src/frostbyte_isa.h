#pragma once

#include <cstddef>
#include <ios>
#include <map>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>
#include <variant>

namespace isa {

enum instruction_type { A, B, C, D };

struct instruction {
  instruction_type type;
  std::byte opcode;
};

struct reg {
  std::byte address;
};

struct instruction_token {
  instruction inst;
  std::variant<std::monostate, reg, std::byte> op0;
  std::variant<std::monostate, reg, std::byte> op1;
};

const std::map<std::string, instruction> instructions = {
    {"NOP", {A, std::byte(0x00)}},
    {"MV", {C, std::byte(0x01)}},
    {"LDI", {D, std::byte(0x02)}},
    {"LD", {B, std::byte(0x03)}},
    {"ST", {B, std::byte(0x04)}},
    {"ADD", {C, std::byte(0x05)}},
    {"SUB", {C, std::byte(0x06)}},
    {"AND", {C, std::byte(0x07)}},
    {"OR", {C, std::byte(0x08)}},
    {"XOR", {C, std::byte(0x09)}},
    {"ADC", {C, std::byte(0x0A)}},
    {"SBC", {C, std::byte(0x0B)}},
    {"HALT", {A, std::byte(0x0C)}},
    {"JMP Z", {A, std::byte(0x0D)}},
    {"JMP C", {A, std::byte(0x0E)}},
    {"JMP NZ", {A, std::byte(0x0F)}},
    {"JMP NC", {A, std::byte(0x10)}},
    {"JMP", {A, std::byte(0x11)}},
    {"CMP", {C, std::byte(0x12)}},
    {"PUSH", {A, std::byte(0xFF)}},
    {"PUSH WZ", {A, std::byte(0x13)}},
    {"PUSH XL", {A, std::byte(0x14)}},
    {"POP", {A, std::byte(0xFF)}},
    {"POP WZ", {A, std::byte(0x15)}},
    {"POP XL", {A, std::byte(0x16)}},
    {"CALL Z", {A, std::byte(0x17)}},
    {"CALL C", {A, std::byte(0x18)}},
    {"CALL NZ", {A, std::byte(0x19)}},
    {"CALL NC", {A, std::byte(0x1A)}},
    {"CALL", {A, std::byte(0xFF)}},
    {"CALL", {A, std::byte(0x1B)}},
    {"RET Z", {A, std::byte(0x1C)}},
    {"RET C", {A, std::byte(0x1D)}},
    {"RET NZ", {A, std::byte(0x1E)}},
    {"RET NC", {A, std::byte(0x1F)}},
    {"RET", {A, std::byte(0x20)}},
    {"RRC", {B, std::byte(0x21)}},
    {"RR", {B, std::byte(0x22)}},
    {"RLC", {B, std::byte(0x23)}},
    {"RL", {B, std::byte(0x24)}},
};

const std::map<std::string, reg> registers = {
    {"G0", {std::byte(0x0)}},  {"ZERO", {std::byte(0x1)}},
    {"WZL", {std::byte(0x2)}}, {"WZH", {std::byte(0x3)}},
    {"PCL", {std::byte(0x4)}}, {"PCH", {std::byte(0x5)}},
    {"SPL", {std::byte(0x6)}}, {"SPH", {std::byte(0x7)}},
    {"XLL", {std::byte(0x8)}}, {"XLH", {std::byte(0x9)}},
    {"G1", {std::byte(0xA)}},  {"G2", {std::byte(0xB)}},
    {"G3", {std::byte(0xC)}},  {"G4", {std::byte(0xD)}},
    {"G5", {std::byte(0xE)}},  {"G6", {std::byte(0xF)}},
};

const std::unordered_set<std::string> valid_jmp_suffix = {"Z", "C", "NZ", "NC"};
const std::unordered_set<std::string> valid_push_suffix = {"WZ", "XL"};
const std::unordered_set<std::string> valid_pop_suffix = {"WZ", "XL"};
const std::unordered_set<std::string> valid_call_suffix = {"Z", "C", "NZ", "NC"};
const std::unordered_set<std::string> valid_ret_suffix = {"Z", "C", "NZ", "NC"};




} // namespace isa