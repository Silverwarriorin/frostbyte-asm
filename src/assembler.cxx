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

} // namespace fb