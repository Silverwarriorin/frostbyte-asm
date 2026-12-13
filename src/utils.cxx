#include "utils.h"
#include <algorithm>
#include <cctype>
#include <string>

void tidy(std::string &str) {
  if (!str.empty()) {
    if (str.back() == '\n') {
      str.pop_back();
    }
    if (str.front() == ',') {
      str.erase(0, 1);
    };
  }

  while (!str.empty() && std::isspace(str.back()))
    str.pop_back();
  while (!str.empty() && std::isspace(str.front())) {
    str.erase(0, 1);
  }

  std::transform(str.begin(), str.end(), str.begin(), ::toupper);
}