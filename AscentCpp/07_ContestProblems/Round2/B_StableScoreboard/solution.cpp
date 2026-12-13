#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Team {
    std::string name;
    int solved;
    int penalty;
    bool eligible;
};

struct RankedTeam {
    std::size_t position;
    std::string name;
    int solved;
    int penalty;
};

void remove_ineligible(std::vector<Team>& teams, int minimum_solved) {
    std::erase_if(teams, [minimum_solved](const Team& team) {
        return !team.eligible || team.solved < minimum_solved;
    });
}

void order_teams(std::vector<Team>& teams) {
    std::ranges::stable_sort(teams, [](const Team& left, const Team& right) {
        if (left.solved != right.solved) return left.solved > right.solved;
        return left.penalty < right.penalty;
    });
}

std::vector<RankedTeam> build_ranking(const std::vector<Team>& teams) {
    std::vector<RankedTeam> ranking;
    ranking.reserve(teams.size());

    std::size_t position = 0;
    for (std::size_t i = 0; i < teams.size(); ++i) {
        if (i == 0 || teams[i].solved != teams[i - 1].solved ||
            teams[i].penalty != teams[i - 1].penalty) {
            position = i + 1;
        }
        ranking.push_back({position, teams[i].name, teams[i].solved, teams[i].penalty});
    }
    return ranking;
}

int main() {
    int n = 0;
    int minimum_solved = 0;
    if (!(std::cin >> n >> minimum_solved)) return 0;

    std::vector<Team> teams;
    teams.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::string status;
        Team team;
        std::cin >> team.name >> team.solved >> team.penalty >> status;
        team.eligible = (status == "YES");
        teams.push_back(std::move(team));
    }

    remove_ineligible(teams, minimum_solved);
    order_teams(teams);
    const std::vector<RankedTeam> ranking = build_ranking(teams);

    if (ranking.empty()) {
        std::cout << "EMPTY\n";
    } else {
        for (const RankedTeam& team : ranking) {
            std::cout << team.position << ' ' << team.name << ' '
                      << team.solved << ' ' << team.penalty << '\n';
        }
    }
    return 0;
}
