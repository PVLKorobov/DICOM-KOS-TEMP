#include "command_parser.h"
#include "annotation_service.h"

int main(int argc, char* argv[]) {
    // Create parser object
    CommandParser parser;
    // Parse passed arguments
    Command cmd = parser.parse(argc, argv);

    // Create service object
    AnnotationService service;

    // Run command
    if (cmd.name == "scan") {
        service.scan_dir(cmd.args.at("path"));
    }
    else if (cmd.name == "annotate") {
        service.annotate_series(
            cmd.args.at("series"),
            cmd.args.at("label")
        );
    }
    else if (cmd.name == "build-kos") {
        service.build_kos(cmd.args.at("series"));
    }

    return 0;
}