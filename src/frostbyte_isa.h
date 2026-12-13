#pragma once

#include <cstddef>
#include <cstdint>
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
  char opcode;
};

struct reg {
  char address;
};

struct instruction_token {
  instruction inst;
  std::variant<std::monostate, reg, int8_t> op0;
  std::variant<std::monostate, reg, int8_t> op1;
};


const std::map<std::string, instruction> instructions = {
    {"NOP", {A, (0x00)}},
    {"MV", {C, (0x01)}},
    {"LDI", {D, (0x02)}},
    {"LD", {B, (0x03)}},
    {"ST", {B, (0x04)}},
    {"ADD", {C, (0x05)}},
    {"SUB", {C, (0x06)}},
    {"AND", {C, (0x07)}},
    {"OR", {C, (0x08)}},
    {"XOR", {C, (0x09)}},
    {"ADC", {C, (0x0A)}},
    {"SBC", {C, (0x0B)}},
    {"HALT", {A, (0x0C)}},
    {"JMP Z", {A, (0x0D)}},
    {"JMP C", {A, (0x0E)}},
    {"JMP NZ", {A, (0x0F)}},
    {"JMP NC", {A, (0x10)}},
    {"JMP", {A, (0x11)}},
    {"CMP", {C, (0x12)}},
    {"PUSH", {A, (0x00)}},
    {"PUSH WZ", {A, (0x13)}},
    {"PUSH XL", {A, (0x14)}},
    {"POP", {A, (0x00)}},
    {"POP WZ", {A, (0x15)}},
    {"POP XL", {A, (0x16)}},
    {"CALL Z", {A, (0x17)}},
    {"CALL C", {A, (0x18)}},
    {"CALL NZ", {A, (0x19)}},
    {"CALL NC", {A, (0x1A)}},
    {"CALL", {A, (0x00)}},
    {"CALL", {A, (0x1B)}},
    {"RET Z", {A, (0x1C)}},
    {"RET C", {A, (0x1D)}},
    {"RET NZ", {A, (0x1E)}},
    {"RET NC", {A, (0x1F)}},
    {"RET", {A, (0x20)}},
    {"RRC", {B, (0x21)}},
    {"RR", {B, (0x22)}},
    {"RLC", {B, (0x23)}},
    {"RL", {B, (0x24)}},
};

const std::map<std::string, reg> registers = {
    {"G0", {(0x00)}},  {"ZERO", {(0x01)}},
    {"WZL", {(0x02)}}, {"WZH", {(0x03)}},
    {"PCL", {(0x04)}}, {"PCH", {(0x05)}},
    {"SPL", {(0x06)}}, {"SPH", {(0x07)}},
    {"XLL", {(0x08)}}, {"XLH", {(0x09)}},
    {"G1", {(0x0A)}},  {"G2", {(0x0B)}},
    {"G3", {(0x0C)}},  {"G4", {(0x0D)}},
    {"G5", {(0x0E)}},  {"G6", {(0x0F)}},
};

const std::unordered_set<std::string> valid_jmp_suffix = {"Z", "C", "NZ", "NC"};
const std::unordered_set<std::string> valid_push_suffix = {"WZ", "XL"};
const std::unordered_set<std::string> valid_pop_suffix = {"WZ", "XL"};
const std::unordered_set<std::string> valid_call_suffix = {"Z", "C", "NZ", "NC"};
const std::unordered_set<std::string> valid_ret_suffix = {"Z", "C", "NZ", "NC"};




} // namespace isa