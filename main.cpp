#include <iostream>
#include <fstream>
#include <string>
#include "Network.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: ./network <network_file>"
                  << std::endl;
        return 1;
    }

    // PART 0 is intentionally commented out.
    /*
    std::ifstream file(argv[1]);

    if (!file.is_open()) {
        std::cout << "Error: could not open file "
                  << argv[1] << std::endl;
        return 1;
    }

    std::string line;

    while (std::getline(file, line)) {
        std::cout << line << std::endl;
    }

    file.close();
    */

    Network network;

    if (!network.load(argv[1])) {
        return 1;
    }

    std::cout << "Network loaded." << std::endl;

    std::string choice;

    while (true) {
        std::cout << std::endl;
        std::cout << "==== MENU ====" << std::endl;
        std::cout << "1. Degrees of separation" << std::endl;
        std::cout << "2. Friend suggestions" << std::endl;
        std::cout << "3. Friend groups" << std::endl;
        std::cout << "4. Network stats" << std::endl;
        std::cout << "5. Hash report (extra credit)" << std::endl;
        std::cout << "6. Quit" << std::endl;
        std::cout << "Choose: ";

        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "1") {
            std::string a;
            std::string b;

            std::cout << "First person: ";
            std::getline(std::cin, a);

            std::cout << "Second person: ";
            std::getline(std::cin, b);

            network.degreesOfSeparation(a, b);
        }
        else if (choice == "2") {
            std::string name;

            std::cout << "Person: ";
            std::getline(std::cin, name);

            network.suggestFriends(name);
        }
        else if (choice == "3") {
            network.friendGroups();
        }
        else if (choice == "4") {
            network.printStats();
        }
        else if (choice == "5") {
            network.hashReport();
        }
        else if (choice == "6") {
            break;
        }
        else {
            std::cout << "Please type a number from 1 to 6."
                      << std::endl;
        }
    }

    std::cout << "Goodbye!" << std::endl;

    return 0;
}