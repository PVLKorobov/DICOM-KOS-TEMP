#include "command_parser.h"


Command CommandParser::parse(int argc, char* argv[]) {
    Command cmd;

    if (argc < 2) return cmd;

    cmd.name = argv[1];

    for (int i = 2; i < argc; i++) {
        std::string arg = argv[i];

        if (arg.rfind("--", 0) == 0 && i + 1 < argc) {
            std::string key = arg.substr(2);
            cmd.args[key] = argv[++i];
        }
        else {
            cmd.args["path"] = arg;
        }
    }

    return cmd;
}