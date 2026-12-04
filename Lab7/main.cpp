#include "treemap.h"
#include <string>
#include <map>

struct account_t    {
    double balance;
    std::string note;
    account_t() : balance(0), note("")  {};
    account_t(double bal) : balance(bal), note("")  {};
};

std::ostream& operator << (std::ostream& os, const account_t& account)  {
    os << account.balance << "€";
    if (account.note != "") {
        os << " (" << account.note << ")";
    }
    return os;
}

struct lanister_t   {
    std::string name;
    lanister_t ()   {};
    lanister_t (const char* name) : name (name)  {};
    bool operator < (const lanister_t& lanister) const  {
        return name < lanister.name;
    }
    bool operator == (const lanister_t& lanister) const {
        return name == lanister.name;
    }
};

std::ostream& operator << (std::ostream& os, const lanister_t& lanister)    {
    os << lanister.name << " Lanister";
    return os;
}

int main () {
    std::map<lanister_t, account_t> map;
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
    // map.display();

    for(auto& [key, value]: map) {
        std::cout << key << " => " << value << std::endl;
    }

    account_t a = 42;
    a.note = "best client ever";
    std::cout << a << std::endl;
    return 0;
}