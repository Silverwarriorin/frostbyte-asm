#include "assembler.h"
#include "include/argparse/argparse.hpp"
#include "log.h"
#include <fstream>
#include <ostream>
#include <string>

struct cmdargs : public argparse::Args {
  std::string &input_file = kwarg("i", "Input file for assembler");
  std::string &output_file =
      kwarg("o", "Output file for assembler").set_default("./build.hex");
  bool &debug = flag("d,debug", "A flag to toggle non-error log output").set_default(false);
};

int main(int argc, char *argv[]) {
  auto args = argparse::parse<cmdargs>(argc, argv);

  set_debug(args.debug);

  // Log the chosen input and output file
  log_inf("Input file: " + args.input_file);
  log_inf("Output file: " + args.output_file);

  std::ifstream input_file(args.input_file);
  std::ofstream output_file(args.output_file);
  // Assembler object

  fb::assembler *assembler = new fb::assembler(output_file, input_file);
  assembler->assemble();
  return 0;
}