#pragma once
#include "frostbyte_isa.h"
#include <common.h>
#include <fstream>
#include <iostream>
#include <vector>

namespace fb {
class assembler {
public:
  enum data_type {
    BINARY,
    HEX,
    DECIMAL,
    OCTAL

  };
  assembler(std::ofstream &output_file, std::ifstream &input_file);
  ~assembler();

  return_code assemble();

private:
  std::ofstream &output_file;
  std::ifstream &input_file;

  std::vector<std::string> raw_token_vector;
  std::vector<isa::instruction_token> parsed_token_vector;

  return_code parse_literal(const std::string &literal, int& parsed_literal);

  void get_tokens();
  return_code parse_tokens();
};
} // namespace fb