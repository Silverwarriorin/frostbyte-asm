#include "assembler.h"
#include "common.h"
#include "frostbyte_isa.h"
#include "log.h"
#include "utils.h"
#include <sstream>
#include <stdexcept>
#include <string>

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

  return SUCCESS;
}

void assembler::get_tokens() {
  // Read file line by line

  std::string token_line;
  std::string token;
  std::vector<std::string> split_token;
  while (std::getline(this->input_file, token_line, '\n')) {
    std::stringstream token_stream(token_line);
    while (token_stream >> token) {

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

      // First, check if the token is equal to ',', if so do nothing
      if (!token.empty()) {
        if (token == " " || token == ",")
          continue;
        else if (token.back() == ',') {
          token.pop_back(); // Remove ,
        }
      } else if (token.empty())
        continue;

      size_t pos = token.find(",");
      if (pos != std::string::npos) { // Check for ARG,ARG
        log_inf("Found token: [" + token.substr(0, pos) + "]");
        log_inf("Found token: [" + token.substr(pos + 1) + "]");
        raw_token_vector.push_back(token.substr(0, pos));
        raw_token_vector.push_back(token.substr(pos + 1));
        continue;
      }

      log_inf("Found token: [" + token + "]");
      this->raw_token_vector.push_back(token);
    }
  }
}

return_code assembler::parse_tokens() {
  if (raw_token_vector.empty()) {
    return SUCCESS;
  }

  isa::instruction current;
  std::string token;

  do {
    token = raw_token_vector.front(); // Grab the first token
    raw_token_vector.erase(raw_token_vector.begin());

    // See if it's a valid token, otherwise throw a syntax error
    try {
      current = isa::instructions.at(token);
    } catch (std::out_of_range) {
      log_error("Syntax error1, unexpected token: " + token);
      return FAILURE;
    }

    // Different instructions have different arguments
    switch (current.type) {

    // Type A instructions have none, but there are different sub types of A
    // instructions, like JMP Z, JMP NC
    case isa::A: {
      if (token == "JMP") {
        if ((!raw_token_vector.empty()) && !(isa::valid_jmp_suffix.find(raw_token_vector.front()) ==
              isa::valid_jmp_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front())},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front());
          raw_token_vector.erase(
              raw_token_vector
                  .begin()); // Push "JMP something" and remove the stray token
        } else {
          parsed_token_vector.push_back({{isa::instructions.at(token)},
                                         std::monostate(),
                                         std::monostate()});
          log_inf("Parsed token: " + token);
        }

      } else if (token == "PUSH") {
        if ((isa::valid_push_suffix.find(raw_token_vector.front()) ==
             isa::valid_push_suffix.end())) {
          log_error("Syntax error, unexpected token: " + token);
          return FAILURE;
        }
        // Next item in the set is a valid jump ending
        parsed_token_vector.push_back(
            {{isa::instructions.at(token + " " + raw_token_vector.front())},
             std::monostate(),
             std::monostate()});
        log_inf("Parsed token: " + token + " " + raw_token_vector.front());
        raw_token_vector.erase(
            raw_token_vector
                .begin()); // Push "JMP something" and remove the stray token
      } else if (token == "POP") {
        if ((isa::valid_pop_suffix.find(raw_token_vector.front()) ==
             isa::valid_pop_suffix.end())) {
          log_error("Syntax error, unexpected token: " + token);
          return FAILURE;
        }
        // Next item in the set is a valid jump ending
        parsed_token_vector.push_back(
            {{isa::instructions.at(token + " " + raw_token_vector.front())},
             std::monostate(),
             std::monostate()});
        log_inf("Parsed token: " + token + " " + raw_token_vector.front());
        raw_token_vector.erase(
            raw_token_vector
                .begin()); // Push "JMP something" and remove the stray token
      } else if (token == "CALL") {
        if ((!raw_token_vector.empty()) && !(isa::valid_call_suffix.find(raw_token_vector.front()) ==
              isa::valid_call_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front())},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front());
          raw_token_vector.erase(
              raw_token_vector
                  .begin()); // Push "CALL something" and remove the stray token
        } else {
          parsed_token_vector.push_back({{isa::instructions.at(token)},
                                         std::monostate(),
                                         std::monostate()});
          log_inf("Parsed token: " + token);
        }
      } else if (token == "RET") {
        if ((!raw_token_vector.empty()) && !(isa::valid_ret_suffix.find(raw_token_vector.front()) ==
              isa::valid_ret_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front())},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front());
          raw_token_vector.erase(
              raw_token_vector
                  .begin()); // Push "RET something" and remove the stray token
        } else {
          parsed_token_vector.push_back({{isa::instructions.at(token)},
                                         std::monostate(),
                                         std::monostate()});
          log_inf("Parsed token: " + token);
        }
      }

      // Non suffix A instructions
      else {
        parsed_token_vector.push_back({{isa::instructions.at(token)},
                                       std::monostate(),
                                       std::monostate()});
      }
      break;
    }
    // Type B instructions have one positional argument, except in the case of
    // LD and ST, but the [WZ] is ignored
    case isa::B: {
      if (token == "ST") {
        // We can drop the WZ
        raw_token_vector.erase(raw_token_vector.begin());

        // But we need to parse R0
        std::string raw_register = raw_token_vector.front();
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error, unexpected token: " + token);
          return FAILURE;
        }

        raw_token_vector.erase(raw_token_vector.begin());
        // Now parsed_reg should be a valid register

        log_inf("Parsed token: " + token + " " + raw_register);

        parsed_token_vector.push_back(
            {{isa::instructions.at(token)}, {parsed_reg}, std::monostate()});

      } else if (token == "LD") {

        // But we need to parse R0
        std::string raw_register = raw_token_vector.front();
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error3, unexpected token: " + token);
          return FAILURE;
        }

        raw_token_vector.erase(raw_token_vector.begin());
        // Now parsed_reg should be a valid register

        log_inf("Parsed token: " + token + " " + raw_register);

        parsed_token_vector.push_back(
            {{isa::instructions.at(token)}, {parsed_reg}, std::monostate()});

        // Drop WZ
        raw_token_vector.erase(raw_token_vector.begin());

      } else {
        // We can now assume that we are on a rot or shift instruction, and the
        // next token is the positional argument

        // We need to parse R0
        std::string raw_register = raw_token_vector.front();
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error4, unexpected token: " + token);
          return FAILURE;
        }

        raw_token_vector.erase(raw_token_vector.begin());
        // Now parsed_reg should be a valid register

        log_inf("Parsed token: " + token + " " + raw_register);

        parsed_token_vector.push_back(
            {{isa::instructions.at(token)}, {parsed_reg}, std::monostate()});
      }
      break;
    }

    case isa::C: {
      // Every type C instruction is OP arg1, arg2
      // We can now assume that we are on a rot or shift instruction, and
      // the next token is the positional argument

      // We need to parse R0
      std::string raw_register0 = raw_token_vector.front();
      isa::reg parsed_reg0;

      // See if it's a valid register token, otherwise throw a syntax error
      try {
        parsed_reg0 = isa::registers.at(raw_register0);
      } catch (std::out_of_range) {
        log_error("Syntax error, unexpected token: " + token);
        return FAILURE;
      }

      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register

      // Parse R1
      std::string raw_register1 = raw_token_vector.front();
      isa::reg parsed_reg1;

      // See if it's a valid register token, otherwise throw a syntax error
      try {
        parsed_reg1 = isa::registers.at(raw_register1);
      } catch (std::out_of_range) {
        log_error("Syntax error, unexpected token: " + token);
        return FAILURE;
      }

      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register
      log_inf("Parsed token: " + token + " " + raw_register0 + "," +
              raw_register1);

      parsed_token_vector.push_back(
          {{isa::instructions.at(token)}, {parsed_reg0}, {parsed_reg1}});
    } break;
    }
  } while (!raw_token_vector.empty());

  return SUCCESS;
}
} // namespace fb