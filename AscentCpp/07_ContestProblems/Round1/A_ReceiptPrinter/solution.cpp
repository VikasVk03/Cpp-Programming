#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    double total = 0.0;
    std::cout << std::fixed << std::setprecision(2);

    for (int i = 0; i < n; ++i) {
        std::string line;
        if (!std::getline(std::cin, line)) break;

        std::istringstream in{line};
        std::string name;
        int qty = 0;
        double price = 0.0;
        in >> name >> qty >> price;

        const double line_total = qty * price;
        total += line_total;

        std::cout << std::left << std::setw(12) << name
                  << std::right << std::setw(3) << qty
                  << " @ " << std::setw(8) << price
                  << std::setw(9) << line_total << '\n';
    }

    std::cout << std::right << std::setw(26) << "TOTAL"
              << std::setw(9) << total << '\n';
    return 0;
}
