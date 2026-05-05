#pragma once
#include <string>
#include <map>


struct Command {
    std::string name;
    std::map<std::string, std::string> args;
};

class CommandParser {
public:
    Command parse(int argc, char* argv[]);
};