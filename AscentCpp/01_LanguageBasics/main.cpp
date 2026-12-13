#include <iostream>
#include <string>
#include <initializer_list>
#include <limits>
#include <cstdint>
#include <vector>

// using namespace std;
enum class Status {
    Pending,
    Approved,
    Rejected
};

enum class PacketType: std::uint8_t {
    Data = 1,
    Acknowledgement = 2,
    Error = 3
};

int main()
{

    Status current = Status::Approved;

    // std::cout << current;

    long long value = 5'000'000'000LL;
    int result = static_cast<int>(value);

    std::cout << value;

    return 0;
}


