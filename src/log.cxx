#include "log.h"
#include "include/termcolor/termcolor.hpp"
#include <iostream>
#include <string>

bool debug = false;
void log_error(const std::string &msg) {
  std::cout << termcolor::red << "ERROR: " << termcolor::reset << msg
            << std::endl;
}

void log_inf(const std::string &msg) {
  if (debug)
    std::cout << termcolor::yellow << "INFO: " << termcolor::reset << msg
              << std::endl;
}

void set_debug(bool &is_debug) { debug = is_debug; }
