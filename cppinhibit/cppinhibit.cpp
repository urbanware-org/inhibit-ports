/*
    CppInhibit - Prevent accidental execution of certain commands
    Simplified C++ port of the Inhibit project
    Copyright (c) 2025 by Ralf Kilian
    Distributed under the MIT License (https://opensource.org/licenses/MIT)

    GitHub: https://github.com/urbanware-org/cinhibit
    GitLab: https://gitlab.com/urbanware-org/cinhibit
*/

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <unistd.h>

#include <readline/readline.h>
#include <readline/history.h>

#define HOSTNAME_MAX 256
#define VERSION "1.0.0"

int main(int argc, char** argv) {

    char hostname[HOSTNAME_MAX];

    if (argc != 2) {
        std::cout << "usage: cppinhibit [--version] \"COMMAND\"" << std::endl;
        return 1;
    }

    if (std::strcmp(argv[1], "--version") == 0) {
        std::cout << VERSION << std::endl;
        return 0;
    }

    std::cout << "\n"
              << "####  ##    ##  ##    ##  ####  #######   ####  ########  ########  #######\n"
              << " ##   ###   ##  ##    ##   ##   ##    ##   ##      ##     ##        ##    ##\n"
              << " ##   ####  ##  ##    ##   ##   ##    ##   ##      ##     ##        ##    ##\n"
              << " ##   ## ## ##  ########   ##   #######    ##      ##     ######    ##    ##\n"
              << " ##   ##  ####  ##    ##   ##   ##    ##   ##      ##     ##        ##    ##\n"
              << " ##   ##   ###  ##    ##   ##   ##    ##   ##      ##     ##        ##    ##\n"
              << "####  ##    ##  ##    ##  ####  #######   ####     ##     ########  #######"
              << std::endl;

    std::cout << "\nWarning! The '" << argv[1] << "' command has been inhibited!" << std::endl;
    std::cout << "\nIn order to proceed you have to confirm the process.\n" << std::endl;

    gethostname(hostname, HOSTNAME_MAX - 1);
    std::cout << "Hostname: " << hostname << std::endl;

    char* line = readline("Confirm:  ");
    
    if (std::strncmp(line, hostname, HOSTNAME_MAX) != 0) {
        std::cout << "\nConfirmation failed. Process canceled.\n" << std::endl;
        std::free(line);
        return 1;
    }
    
    std::cout << "\nConfirmation successful. Proceeding.\n" << std::endl;
    std::system(argv[1]);

    std::free(line);
    return 0;

}
