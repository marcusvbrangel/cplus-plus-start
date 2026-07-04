#pragma once

#include "Project.hpp"

#include <iosfwd>

class ConsoleReport {
  public:
    static void print(const Project& project, std::ostream& output);
};
