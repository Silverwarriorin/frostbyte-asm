#pragma once
#include <fstream>
#include <iostream>
#include "frostbyte_isa.h"
#include <common.h>
#include <vector>

namespace fb {
class assembler {
public:
  assembler(std::ofstream &output_file, std::ifstream &input_file);
  ~assembler();

  
  return_code assemble();

private:
  std::ofstream &output_file;
  std::ifstream &input_file;

  std::vector<std::string> raw_token_vector;
  std::vector<isa::instruction_token> parsed_token_vector;

  void get_tokens();
  return_code parse_tokens();
};
} // namespace fb