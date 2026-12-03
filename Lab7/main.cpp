#include "treemap.h"
#include <string>

int main () {
    treemap_t<std::string, double>::pair_t pair = {"Tyrion", 2.0};
    std::cout << pair.key << ": " << pair.value << "€" << std::endl;
    treemap_t<std::string, double> map;
    std::string name;

    map["Tyrion"] = 2;
    map["Jaime"] = 15;
    map["Cersei"] = 63;
    map["Tywin"] = 75;
    map["Kevan"] = 48;
    map["Lancel"] = 70;
    map["Alton"] = 54;
    map["Martyn"] = 32;
    map["Willem"] = 6;
    std::cout << map.at("Kevan") << std::endl;
    map.display();

    for(auto& [key, value]: map) {
        std::cout << key << " => " << value << std::endl;
    }
    return 0;
};