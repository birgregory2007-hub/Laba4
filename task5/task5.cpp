#include <iostream>
#include <vector>
#include <random>
#include <functional>
#include <locale>

using namespace std;

bool kindAction(int currentRound, const vector<bool>& myHistory, const vector<bool>& enemyHistory) {
    return true;
}

bool cruelAction(int currentRound, const vector<bool>& myHistory, const vector<bool>& enemyHistory) {
    return false;
}

bool mirrorAction(int currentRound, const vector<bool>& myHistory, const vector<bool>& enemyHistory) {
    if (currentRound == 0) return true;
    return enemyHistory.back();
}

pair<int, int> startBattle(function<bool(int, const vector<bool>&, const vector<bool>&)> tacticA,
                           function<bool(int, const vector<bool>&, const vector<bool>&)> tacticB,
                           int totalRounds) {
    vector<bool> recordA, recordB;
    int pointsA = 0, pointsB = 0;
    
    for (int step = 0; step < totalRounds; ++step) {
        bool decisionA = tacticA(step, recordA, recordB);
        bool decisionB = tacticB(step, recordB, recordA);
        
        recordA.push_back(decisionA);
        recordB.push_back(decisionB);
        
        if (decisionA && decisionB) {
            pointsA += 24; pointsB += 24;
        } else if (!decisionA && !decisionB) {
            pointsA += 4; pointsB += 4;
        } else if (decisionA && !decisionB) {
            pointsA += 0; pointsB += 20;
        } else {
            pointsA += 20; pointsB += 0;
        }
    }
    return {pointsA, pointsB};
}

int main() {
    setlocale(LC_ALL, "rus");
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<> roundRange(100, 200);
    
    vector<pair<string, function<bool(int, const vector<bool>&, const vector<bool>&)>>> players = {
        {"Добряк", kindAction},
        {"Злодей", cruelAction},
        {"Зеркало", mirrorAction}
    };
    
    for (size_t i = 0; i < players.size(); ++i) {
        for (size_t j = i + 1; j < players.size(); ++j) {
            int rounds = roundRange(generator);
            auto result = startBattle(players[i].second, players[j].second, rounds);
            cout << "Битва \"" << players[i].first << "\" против \"" << players[j].first
                 << "\" (" << rounds << " раундов):\n";
            cout << "  Результат: " << result.first << " : " << result.second << "\n";
        }
    }
    
    return 0;
}
