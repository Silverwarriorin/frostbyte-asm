#pragma once
#include "frostbyte_isa.h"
#include <common.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>

namespace fb {

struct token {
  std::string token;
  int number;
};

class assembler {
public:
  assembler(std::ofstream &output_file, std::ifstream &input_file);
  ~assembler();

  return_code assemble();

private:
  std::ofstream &output_file;
  std::ifstream &input_file;

  std::queue<fb::token> raw_token_vector;
  std::queue<isa::instruction_token> parsed_token_vector;

  return_code parse_literal(const std::string &literal, int& parsed_literal, const int& token_line);
  return_code dump_file();

  void get_tokens();
  return_code parse_tokens();
};
} // namespace fb