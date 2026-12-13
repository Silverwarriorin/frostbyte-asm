#include "assembler.h"
#include "common.h"
#include "frostbyte_isa.h"
#include "log.h"
#include "utils.h"
#include <algorithm>
#include <charconv>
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
          log_inf("Ignoring commented line: " + token_line + " on line " + std::to_string(line));
          ignore_line = true;
          break;
        }
      } else if (token.empty())
        continue;

      size_t pos = token.find(",");
      if (pos != std::string::npos) { // Check for ARG,ARG
        log_inf("Found token: [" + token.substr(0, pos) + "]");
        log_inf("Found token: [" + token.substr(pos + 1) + "]");
        raw_token_vector.push_back({token.substr(0, pos), line});
        raw_token_vector.push_back({token.substr(pos + 1), line});
        continue;
      }

      log_inf("Found token: [" + token + "]");
      this->raw_token_vector.push_back({token, line});
    }
    line++;
  }
}

return_code assembler::parse_tokens() {
  if (raw_token_vector.empty()) {
    return SUCCESS;
  }

  isa::instruction current;
  std::string token;
  int token_line;

  do {
    token = raw_token_vector.front().token; // Grab the first token
    token_line = raw_token_vector.front().number;
    
    raw_token_vector.erase(raw_token_vector.begin());

    // See if it's a valid token, otherwise throw a syntax error
    try {
      current = isa::instructions.at(token);
    } catch (std::out_of_range) {
      log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
      return FAILURE;
    }

    // Different instructions have different arguments
    switch (current.type) {

    // Type A instructions have none, but there are different sub types of A
    // instructions, like JMP Z, JMP NC
    case isa::A: {
      if (token == "JMP") {
        if ((!raw_token_vector.empty()) &&
            !(isa::valid_jmp_suffix.find(raw_token_vector.front().token) ==
              isa::valid_jmp_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front().token)},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front().token);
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
        if ((isa::valid_push_suffix.find(raw_token_vector.front().token) ==
             isa::valid_push_suffix.end())) {
          log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
          return FAILURE;
        }
        // Next item in the set is a valid jump ending
        parsed_token_vector.push_back(
            {{isa::instructions.at(token + " " + raw_token_vector.front().token)},
             std::monostate(),
             std::monostate()});
        log_inf("Parsed token: " + token + " " + raw_token_vector.front().token);
        raw_token_vector.erase(
            raw_token_vector
                .begin()); // Push "JMP something" and remove the stray token
      } else if (token == "POP") {
        if ((isa::valid_pop_suffix.find(raw_token_vector.front().token) ==
             isa::valid_pop_suffix.end())) {
          log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
          return FAILURE;
        }
        // Next item in the set is a valid jump ending
        parsed_token_vector.push_back(
            {{isa::instructions.at(token + " " + raw_token_vector.front().token)},
             std::monostate(),
             std::monostate()});
        log_inf("Parsed token: " + token + " " + raw_token_vector.front().token);
        raw_token_vector.erase(
            raw_token_vector
                .begin()); // Push "JMP something" and remove the stray token
      } else if (token == "CALL") {
        if ((!raw_token_vector.empty()) &&
            !(isa::valid_call_suffix.find(raw_token_vector.front().token) ==
              isa::valid_call_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front().token)},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front().token);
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
        if ((!raw_token_vector.empty()) &&
            !(isa::valid_ret_suffix.find(raw_token_vector.front().token) ==
              isa::valid_ret_suffix.end())) {
          // Next item in the set is a valid jump ending
          parsed_token_vector.push_back(
              {{isa::instructions.at(token + " " + raw_token_vector.front().token)},
               std::monostate(),
               std::monostate()});
          log_inf("Parsed token: " + token + " " + raw_token_vector.front().token);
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
        std::string raw_register = raw_token_vector.front().token;
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
          return FAILURE;
        }

        raw_token_vector.erase(raw_token_vector.begin());
        // Now parsed_reg should be a valid register

        log_inf("Parsed token: " + token + " " + raw_register);

        parsed_token_vector.push_back(
            {{isa::instructions.at(token)}, {parsed_reg}, std::monostate()});

      } else if (token == "LD") {

        // But we need to parse R0
        std::string raw_register = raw_token_vector.front().token;
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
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
        std::string raw_register = raw_token_vector.front().token;
        isa::reg parsed_reg;

        // See if it's a valid register token, otherwise throw a syntax error
        try {
          parsed_reg = isa::registers.at(raw_register);
        } catch (std::out_of_range) {
          log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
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
      std::string raw_register0 = raw_token_vector.front().token;
      isa::reg parsed_reg0;

      // See if it's a valid register token, otherwise throw a syntax error
      try {
        parsed_reg0 = isa::registers.at(raw_register0);
      } catch (std::out_of_range) {
        log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
        return FAILURE;
      }

      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register

      // Parse R1
      std::string raw_register1 = raw_token_vector.front().token;
      isa::reg parsed_reg1;

      // See if it's a valid register token, otherwise throw a syntax error
      try {
        parsed_reg1 = isa::registers.at(raw_register1);
      } catch (std::out_of_range) {
        log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
        return FAILURE;
      }

      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register
      log_inf("Parsed token: " + token + " " + raw_register0 + "," +
              raw_register1);

      parsed_token_vector.push_back(
          {{isa::instructions.at(token)}, {parsed_reg0}, {parsed_reg1}});
    } break;
    case isa::D: {
      // Every type D instruction is OP arg1, imm8
      // We need to parse R0
      std::string raw_register0 = raw_token_vector.front().token;
      isa::reg parsed_reg0;

      // See if it's a valid register token, otherwise throw a syntax error
      try {
        parsed_reg0 = isa::registers.at(raw_register0);
      } catch (std::out_of_range) {
        log_error("Syntax error, unexpected token: " + token + " on line " + std::to_string(token_line));
        return FAILURE;
      }

      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register

      // Parse imm8
      std::string raw_immediate = raw_token_vector.front().token;
      int parsed_immediate;

      // See if it's a valid literal token, otherwise return failure
      if (assembler::parse_literal(raw_immediate, parsed_immediate, token_line) !=
          SUCCESS) {
        return FAILURE;
      }

      // Great, it's valid
      raw_token_vector.erase(raw_token_vector.begin());
      // Now parsed_reg should be a valid register
      log_inf("Parsed token: " + token + " " + raw_register0 + "," +
              std::to_string(parsed_immediate));

      parsed_token_vector.push_back({{isa::instructions.at(token)},
                                     {parsed_reg0},
                                     {std::byte(parsed_immediate)}});
    } break;
    }
  } while (!raw_token_vector.empty());

  return SUCCESS;
}

return_code assembler::parse_literal(const std::string &literal,
                                     int &parsed_literal, const int& token_line) {
  std::vector<char> literal_vector(literal.begin(), literal.end());

  /*
    Handles empty call, in the parser, this would look like LDI R0,
    Theoretically, a syntax error would've been thrown earlier anyway, but it
    never hurts to check
  */
  if (literal_vector.empty()) {
    log_error("Syntax error, expected numeric literal on line " + std::to_string(token_line));
    return FAILURE;
  } else if (literal_vector.front() == '0') {
    // Handles 0xblabla for the front character
    literal_vector.erase(literal_vector.begin());
  }

  // Pop the front character
  char front = literal_vector.front();
  literal_vector.erase(literal_vector.begin());
  if (front == 'X' || front == 'H') {
    /*
      Data is a hex code, like 0xFF or 0hB6

      First we want to verify that the size of the hex is only 2 digits (8 bits)
      Otherwise, throw a syntax error
    */
    if (literal_vector.size() != 2) {
      log_error("Syntax error, hex value out of range on line " + std::to_string(token_line));
    }

    /*
      Our hex value is good now
    */
    auto [ptr, ec] = std::from_chars(
        literal_vector.data(), literal_vector.data() + 1, parsed_literal, 16);
    if (ec == std::errc()) {
      log_inf("Valid hex literal parsed: " + std::to_string(parsed_literal));
      return SUCCESS;
    } else if (ec == std::errc::invalid_argument) {
      log_error("Syntax error, invalid hex literal found on line " + std::to_string(token_line));
      return FAILURE;
    } else if (ec == std::errc::result_out_of_range) {
      log_error("Syntax error, hex value out of range on line " + std::to_string(token_line));
      return FAILURE;
    }

  } else if (front == 'B') {
    /*
      Data is a binary code, like 0b00000000 or 0x11111010

      First we want to verify that the size of the binary is only 8 digits (8
      bits) Otherwise, throw a syntax error
    */
    if (literal_vector.size() != 8) {
      log_error("Syntax error, binary value out of range on line " + std::to_string(token_line));
    }

    /*
      Our binary value is good now
    */
    auto [ptr, ec] = std::from_chars(
        literal_vector.data(), literal_vector.data() + 7, parsed_literal, 2);
    if (ec == std::errc()) {
      log_inf("Valid binary literal parsed: " + std::to_string(parsed_literal));
      return SUCCESS;
    } else if (ec == std::errc::invalid_argument) {
      log_error("Syntax error, invalid binary literal found on line " + std::to_string(token_line));
      return FAILURE;
    } else if (ec == std::errc::result_out_of_range) {
      log_error("Syntax error, binary value out of range!");
      return FAILURE;
    }

  } else if (front == 'D') {
    /*
      Data is a decimal value, like 25 or 631 (invalid)
    */

    // We can't say for certain how large the value is yet.
    auto [ptr, ec] = std::from_chars(
        literal_vector.data(), literal_vector.data() + literal_vector.size(),
        parsed_literal, 10);
    if (ec == std::errc()) {
      if (parsed_literal > 255) {
        log_error("Syntax error, decimal value out of range on line " + std::to_string(token_line));
        return FAILURE;
      }
      log_inf("Valid decimal literal parsed: " +
              std::to_string(parsed_literal));
      return SUCCESS;
    } else if (ec == std::errc::invalid_argument) {
      log_error("Syntax error, invalid decimal literal found on line " + std::to_string(token_line));
      return FAILURE;
    } else if (ec == std::errc::result_out_of_range) {
      log_error("Syntax error, decimal value out of range on line " + std::to_string(token_line));
      return FAILURE;
    }

  } else if (front == 'O') {
    /*
      Data is an octal value, like 0o377 or 0o000 (invalid)
    */

    // Similarly to the decimal situation, we will allow a bit of leeway since
    // octal is odd
    auto [ptr, ec] = std::from_chars(
        literal_vector.data(), literal_vector.data() + literal_vector.size(),
        parsed_literal, 8);
    if (ec == std::errc()) {
      if (parsed_literal > 255) {
        // Rather than hard checking its size in the list, we check its parsed
        // value
        log_error("Syntax error, octal value out of range on line " + std::to_string(token_line));
        return FAILURE;
      }
      log_inf("Valid octal literal parsed: " + std::to_string(parsed_literal));
      return SUCCESS;
    } else if (ec == std::errc::invalid_argument) {
      log_error("Syntax error, invalid octal literal found on line " + std::to_string(token_line));
      return FAILURE;
    } else if (ec == std::errc::result_out_of_range) {
      log_error("Syntax error, octal value out of range on line " + std::to_string(token_line));
      return FAILURE;
    }

  } else {
    log_error("Unexpected literal type on line: " + std::to_string(token_line) + std::string(1, front));
    return FAILURE;
  }
  return FAILURE;
}
} // namespace fb