#include "assembler.h"
#include "common.h"
#include "frostbyte_isa.h"
#include "log.h"
#include "utils.h"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>

namespace fb {
assembler::assembler(std::ofstream &output_file, std::ifstream &input_file)
    : output_file(output_file), input_file(input_file) {}

assembler::~assembler() {}

return_code assembler::assemble() {

  if (!this->input_file.is_open() || !this->output_file.is_open()) {
    return FILE_ERROR;
  }

  assembler::get_tokens();
  assembler::parse_tokens();
  assembler::dump_file();

  return SUCCESS;
}

void assembler::get_tokens() {
  // Read file line by line

  std::string token_line;
  std::string token;
  std::vector<std::string> split_token;
  bool ignore_line = false;
  int line = 1;
  while (std::getline(this->input_file, token_line, '\n')) {
    ignore_line = false;
    std::stringstream token_stream(token_line);
    while (token_stream >> token) {

      if (ignore_line) {
        break;
      }

      // Tidy token of trailing/leading spaces
      tidy(token);

      /*
      We want to sanitize our tokens b4 pushing into the vector,
      here are some formats we will support:

      OPERAND ARG,ARG
      OPERAND ARD, ARG
      OPERAND ARG , ARG

      OPERAND

      OPERAND ARG

      Anything else we will throw a syntax error, but later.
      */

      // First, check if the token is equal to ',', if so do nothing, also check
      // if token is equal to #
      if (!token.empty()) {
        if (token == " " || token == ",")
          continue;
        else if (token.back() == ',') {
          token.pop_back(); // Remove ,
        } else if ((token.front() == '#' || token == "#") ||
                   (token.front() == ';' || token == ";") ||
                   (token == "//" ||
                    ((token.size() >= 2) &&
                     (token.front() == '/' && token.at(1) == '/')))) {
          // We want to treat hashtags as comments, and ignore the rest of the
          // line
          log_inf("Ignoring commented line: " + token_line);
          ignore_line = true;
          break;
        }
      } else if (token.empty())
        continue;

      size_t pos = token.find(",");
      if (pos != std::string::npos) { // Check for ARG,ARG
        log_inf("Found token: [" + token.substr(0, pos) + "]");
        log_inf("Found token: [" + token.substr(pos + 1) + "]");
        raw_token_vector.push({token.substr(0, pos), line});
        raw_token_vector.push({token.substr(pos + 1), line});
        continue;
      }

      log_inf("Found token: [" + token + "]");
      this->raw_token_vector.push({token, line});
    }
    line++;
  }
}

return_code assembler::dump_file() {

  // Check to make sure we actually have instructions to compile, and that the
  // output file is ready
  if (parsed_token_vector.empty() || output_file.bad()) {
    return FAILURE;
  }

  bool has_register = false;
  char register_byte = 0x00;

  isa::instruction_token current_token;
  do {
    current_token = parsed_token_vector.front();
    parsed_token_vector.pop();

    output_file.put(current_token.inst.opcode);

    if (std::holds_alternative<isa::reg>(current_token.op0)) {
      register_byte =
          register_byte | (std::get<isa::reg>(current_token.op0).address << 4);
      has_register = true;
    } else if (std::holds_alternative<int8_t>(current_token.op0)) {
      output_file.put(std::get<int8_t>(current_token.op0));
    }

    if (std::holds_alternative<isa::reg>(current_token.op1)) {
      register_byte =
          register_byte | (std::get<isa::reg>(current_token.op1).address);
    } else if (std::holds_alternative<int8_t>(current_token.op1)) {
      output_file.put(std::get<int8_t>(current_token.op1));
    }

    if (has_register) {
      output_file.put(register_byte);
    }

    register_byte = 0x00;
  } while (!parsed_token_vector.empty());

  output_file.close();

  if (output_file.is_open()) {
    return FAILURE;
  }
  return SUCCESS;
}

} // namespace fb