#include <iostream>
#include <string>
#include <vector>

struct monster_t    {
    std::string name;
    int hp;
};

std::ostream& operator << (std::ostream& os, const monster_t& m)    {
    os << "Name: " << m.name << ", HP: " << m.hp;
    return os;
}

int main()  {
    monster_t m = {"Pikachu", 100};
    std::cout << m << std::endl;
    std::vector<monster_t> army;
    for (int i = 0; i < 10; i++)    {
        army.push_back({"Pikachu-" + std::to_string(i), 100});
    }

    for (auto& m : army)    {
        std::cout << m << std::endl;
    }
    return 0;
}