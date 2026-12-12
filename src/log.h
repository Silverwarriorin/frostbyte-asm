#pragma once
#include <string>

void log_error(const std::string& msg);
void log_inf(const std::string& msg);

void set_debug(bool& is_debug);
