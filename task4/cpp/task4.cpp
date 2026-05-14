#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <locale>

using namespace std;

vector<int> borda_count(const vector<vector<int>>& rankings, int candidates) {
    vector<int> scores(candidates, 0);
    for (const auto& rank : rankings) {
        for (size_t pos = 0; pos < rank.size(); ++pos) {
            scores[rank[pos]] += (candidates - 1 - pos);
        }
    }
    return scores;
}

bool beats(const vector<vector<int>>& rankings, int a, int b) {
    int wins = 0;
    for (const auto& rank : rankings) {
        auto pos_a = find(rank.begin(), rank.end(), a) - rank.begin();
        auto pos_b = find(rank.begin(), rank.end(), b) - rank.begin();
        if (pos_a < pos_b) ++wins;
    }
    return wins > (rankings.size() - wins);
}

int condorcet_winner(const vector<vector<int>>& rankings, int candidates) {
    for (int c = 0; c < candidates; ++c) {
        bool is_winner = true;
        for (int other = 0; other < candidates; ++other) {
            if (other == c) continue;
            if (!beats(rankings, c, other)) {
                is_winner = false;
                break;
            }
        }
        if (is_winner) return c;
    }
    return -1;
}

int main() {
    setlocale(LC_ALL, "rus");
    vector<vector<int>> rankings;
    
    for (int i = 0; i < 5; ++i) rankings.push_back({0, 1, 2});
    for (int i = 0; i < 6; ++i) rankings.push_back({1, 2, 0});
    for (int i = 0; i < 4; ++i) rankings.push_back({2, 0, 1});
    rankings.push_back({0, 2, 1});
    
    const int CANDIDATES = 3;
    vector<string> names = {"A", "B", "C"};
    
    auto scores = borda_count(rankings, CANDIDATES);
    int borda_winner = max_element(scores.begin(), scores.end()) - scores.begin();
    
    cout << "Баллы Борда:\n";
    for (int i = 0; i < CANDIDATES; ++i)
        cout << names[i] << ": " << scores[i] << "\n";
    cout << "Победитель по Борда: " << names[borda_winner] << "\n";
    
    int cond_winner = condorcet_winner(rankings, CANDIDATES);
    if (cond_winner != -1)
        cout << "Победитель по Кондорсе: " << names[cond_winner] << "\n";
    else
        cout << "Победитель по Кондорсе не определён (парадокс Кондорсе)\n";
    
    return 0;
}
