#include "log.h"
#include <string>
#include <iostream>
#include "include/termcolor/termcolor.hpp"

bool debug = false;
void log_error(const std::string& msg) {
    if (debug)
        std::cout << termcolor::red << "ERROR: " << termcolor::reset << msg << std::endl;
}

void log_inf(const std::string& msg) {
    if (debug)
        std::cout << termcolor::yellow << "INFO: " << termcolor::reset << msg << std::endl;
}

void set_debug(bool &is_debug) {
    debug = is_debug;
}
