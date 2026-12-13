#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class SeatRegistry {
public:
    bool assign(const std::string& name, int seat) {
        if (by_name_.contains(name) || by_seat_.contains(seat)) return false;
        by_name_.emplace(name, seat);
        by_seat_.emplace(seat, name);
        return true;
    }

    bool move(const std::string& name, int new_seat) {
        const auto person = by_name_.find(name);
        if (person == by_name_.end()) return false;
        if (person->second == new_seat) return true;
        if (by_seat_.contains(new_seat)) return false;

        const int old_seat = person->second;
        by_seat_.erase(old_seat);
        person->second = new_seat;
        by_seat_.emplace(new_seat, name);
        return true;
    }

    bool swap_people(const std::string& first, const std::string& second) {
        const auto first_person = by_name_.find(first);
        const auto second_person = by_name_.find(second);
        if (first_person == by_name_.end() || second_person == by_name_.end()) {
            return false;
        }
        if (first_person == second_person) return true;

        const int first_seat = first_person->second;
        const int second_seat = second_person->second;
        std::swap(first_person->second, second_person->second);
        by_seat_.at(first_seat) = second;
        by_seat_.at(second_seat) = first;
        return true;
    }

    bool leave(const std::string& name) {
        const auto person = by_name_.find(name);
        if (person == by_name_.end()) return false;
        by_seat_.erase(person->second);
        by_name_.erase(person);
        return true;
    }

    std::optional<int> where(const std::string& name) const {
        const auto person = by_name_.find(name);
        if (person == by_name_.end()) return std::nullopt;
        return person->second;
    }

    std::optional<std::string> who(int seat) const {
        const auto place = by_seat_.find(seat);
        if (place == by_seat_.end()) return std::nullopt;
        return place->second;
    }

    std::vector<std::pair<int, std::string>> seating() const {
        std::vector<std::pair<int, std::string>> result;
        result.reserve(by_seat_.size());
        for (const auto& entry : by_seat_) result.push_back(entry);
        return result;
    }

private:
    std::unordered_map<std::string, int> by_name_;
    std::map<int, std::string> by_seat_;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;

    SeatRegistry registry;
    for (int i = 0; i < n; ++i) {
        std::string command;
        std::cin >> command;

        if (command == "ASSIGN") {
            std::string name;
            int seat = 0;
            std::cin >> name >> seat;
            std::cout << (registry.assign(name, seat) ? "ASSIGNED" : "DENIED") << '\n';
        } else if (command == "MOVE") {
            std::string name;
            int seat = 0;
            std::cin >> name >> seat;
            std::cout << (registry.move(name, seat) ? "MOVED" : "DENIED") << '\n';
        } else if (command == "SWAP") {
            std::string first;
            std::string second;
            std::cin >> first >> second;
            std::cout << (registry.swap_people(first, second) ? "SWAPPED" : "DENIED") << '\n';
        } else if (command == "LEAVE") {
            std::string name;
            std::cin >> name;
            std::cout << (registry.leave(name) ? "LEFT" : "MISSING") << '\n';
        } else if (command == "WHERE") {
            std::string name;
            std::cin >> name;
            const auto seat = registry.where(name);
            if (seat) std::cout << *seat << '\n';
            else std::cout << "MISSING\n";
        } else {
            int seat = 0;
            std::cin >> seat;
            const auto name = registry.who(seat);
            if (name) std::cout << *name << '\n';
            else std::cout << "EMPTY\n";
        }
    }

    std::cout << "SEATING\n";
    const auto final_seating = registry.seating();
    if (final_seating.empty()) {
        std::cout << "EMPTY\n";
    } else {
        for (const auto& [seat, name] : final_seating) {
            std::cout << seat << ' ' << name << '\n';
        }
    }
    return 0;
}
