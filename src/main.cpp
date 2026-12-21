#include "native_harness/version.hpp"

#include <iostream>
#include <string_view>

#include <spdlog/spdlog.h>

namespace {

void print_help()
{
    std::cout
        << "native-harness - native C++ security assessment harness\n\n"
        << "Usage:\n"
        << "  native-harness [options]\n\n"
        << "Options:\n"
        << "  -h, --help       Show this help message\n"
        << "  -V, --version    Show version information\n";
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc > 1) {
        const std::string_view argument{argv[1]};

        if (argument == "--help" || argument == "-h") {
            print_help();
            return 0;
        }

        if (argument == "--version" || argument == "-V") {
            std::cout << native_harness::project_name << ' '
                      << native_harness::version << '\n';
            return 0;
        }

        spdlog::error("Unknown option: {}", argument);
        std::cerr << "Run 'native-harness --help' for usage.\n";
        return 2;
    }

    spdlog::info("{} {} initialized",
                 native_harness::project_name,
                 native_harness::version);
    spdlog::info("Foundation build is ready.");
    return 0;
}