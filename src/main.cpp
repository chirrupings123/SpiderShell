#include "shell.hpp"

int main(int argc, char* argv[]) {
    spider::Shell shell;
    if (argc > 2 && std::string(argv[1]) == "-c") return shell.runCommand(argv[2]);
    return shell.run();
}
