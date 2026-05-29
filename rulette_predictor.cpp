#include <algorithm>
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

constexpr uint32_t LCG_MULTIPLIER = 0x41C64E6Du;
constexpr uint32_t LCG_INCREMENT = 0x3039u;
constexpr uint32_t LCG_MASK = 0x7FFFFFFFu;
constexpr uint32_t MAX_SEED = 0x7FFFFFFFu;
constexpr int HISTORY_LENGTH = 10;
constexpr int RESULT_MODULO = 37;

uint32_t nextState(uint32_t state) {
    return static_cast<uint32_t>((static_cast<uint64_t>(LCG_MULTIPLIER) * state + LCG_INCREMENT) & LCG_MASK);
}

int main() {
    std::vector<int> history(HISTORY_LENGTH);
    std::cout << "Введите 10 последних чисел (0..36), разделенных пробелом или переводом строки:\n";

    for (int i = 0; i < HISTORY_LENGTH; ++i) {
        if (!(std::cin >> history[i])) {
            std::cout << "Ошибка: неверный ввод. Требуются 10 целых чисел от 0 до 36.\n";
            return 1;
        }
        if (history[i] < 0 || history[i] >= RESULT_MODULO) {
            std::cout << "Ошибка: число должно быть в диапазоне 0..36.\n";
            return 1;
        }
    }

    uint32_t bestMatchCount = 0;
    uint64_t exactMatchStates = 0;
    std::array<uint64_t, RESULT_MODULO> nextPredictionCount{};

    for (uint32_t seed = 0; seed <= MAX_SEED; ++seed) {
        uint32_t state = seed;
        uint32_t matchCount = 0;

        for (int i = 0; i < HISTORY_LENGTH; ++i) {
            for (int j = 0; j < 3; ++j) {
                state = nextState(state);
            }
            if (static_cast<int>(state % RESULT_MODULO) == history[i]) {
                ++matchCount;
            }

            if (matchCount + (HISTORY_LENGTH - i - 1) < bestMatchCount) {
                break;
            }
        }

        if (matchCount < bestMatchCount) {
            continue;
        }

        uint32_t predictedNext = static_cast<uint32_t>(nextState(state) % RESULT_MODULO);

        if (matchCount > bestMatchCount) {
            bestMatchCount = matchCount;
            nextPredictionCount.fill(0);
        }

        nextPredictionCount[predictedNext] += 1;

        if (matchCount == HISTORY_LENGTH) {
            exactMatchStates += 1;
        }
    }

    uint64_t totalPredictionCount = 0;
    for (uint64_t count : nextPredictionCount) {
        totalPredictionCount += count;
    }

    std::vector<std::pair<int, uint64_t>> orderedPredictions;
    orderedPredictions.reserve(RESULT_MODULO);
    for (int value = 0; value < RESULT_MODULO; ++value) {
        if (nextPredictionCount[value] > 0) {
            orderedPredictions.emplace_back(value, nextPredictionCount[value]);
        }
    }

    std::sort(orderedPredictions.begin(), orderedPredictions.end(), [](auto const &a, auto const &b) {
        return a.second > b.second;
    });

    double confidence = (static_cast<double>(bestMatchCount) / HISTORY_LENGTH) * 100.0;
    if (exactMatchStates > 0) {
        confidence = 100.0;
    }

    std::cout << "\nРезультат:\n";
    std::cout << std::fixed << std::setprecision(2);
    if (!orderedPredictions.empty()) {
        std::cout << "Топ-3 вероятных числа:\n";
        for (size_t i = 0; i < orderedPredictions.size() && i < 3; ++i) {
            int value = orderedPredictions[i].first;
            double probability = static_cast<double>(orderedPredictions[i].second) / static_cast<double>(totalPredictionCount) * 100.0;
            std::cout << i + 1 << ". " << value << " (" << probability << "% )\n";
        }
    } else {
        std::cout << "Нет подходящих состояний для предсказания.\n";
    }
    std::cout << "Уверенность: " << confidence << "%\n";

    if (exactMatchStates > 0) {
        std::cout << "Найдено точных состояний: " << exactMatchStates << ".\n";
    } else {
        std::cout << "Лучшее совпадение: " << bestMatchCount << " из " << HISTORY_LENGTH << " чисел.\n";
    }

    return 0;
}
