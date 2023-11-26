#include <vector>

std::vector<std::vector<std::vector<std::vector<int>>>> LightsOfTilesOfMap(
    10, std::vector<std::vector<std::vector<int>>>(
            10, std::vector<std::vector<int>>(
                    10, std::vector<int>(
                            18, 0))));

int main() {
    LightsOfTilesOfMap[1][1][1] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    return 0;
}