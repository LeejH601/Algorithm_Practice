#include <iostream>
#include <utility>
#include <ranges>
//#include <format>
#include <vector>

constexpr int MAX_INPUT_NUMBER_COUNT = 100000;
constexpr int MAX_INPUT_RANGE_COUHNT = 100000;
constexpr int MAX_NUM = 1000;
constexpr int MIN_NUM = 1;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int nNumber;
    int nRange;
    std::vector<int> numbers;
    std::vector<std::pair<int, int>> ranges;
    std::vector<unsigned long long> sums;

    try
    {
        std::cin >> nNumber >> nRange;

        if (nNumber > MAX_INPUT_NUMBER_COUNT)
            throw std::string("Error big number");

        if (!(nRange > 0 || nRange <= MAX_INPUT_RANGE_COUHNT))
            throw std::string("Error big range");

        numbers.reserve(nNumber);
        sums.reserve(nNumber + 1);
        sums.emplace_back(0);

        for (auto i : std::ranges::views::iota(0, nNumber))
        {
            int n;
            std::cin >> n;
            if (n < 1 || n > MAX_NUM)
            {
                std::string msg; // backjun에서 std::format을 못 써서 임시 조치
                msg.resize(64);
                //std::sprintf(msg.data(), "Error only use number in [%d - %d]", MIN_NUM, MAX_NUM);
                throw msg;
            }

            numbers.emplace_back(n);
            sums.emplace_back(sums.back() + n);
        }

        for (auto i : std::ranges::views::iota(0, nRange))
        {
            int l, r;
            std::cin >> l >> r;
            if (l < 1 || l > nNumber || r < 1 || r > nNumber) // 입력으로 받은 숫자의 개수를 초과하면 잘못된 range
                throw std::string("Error wrong range");

            if (l < r) // range를 오름차순으로
            {
                ranges.emplace_back(l, r);
            }
            else
            {
                ranges.emplace_back(r, l);
            }
        }
    }
    catch (std::exception& e)
    {
        std::cout << e.what();
    }
    catch (...)
    {
        std::cout << "Error Unkown \n";
    }


    for (auto i : std::ranges::views::iota(0, nRange))
    {
        unsigned long long result = 0; // 위에서 자연수임이 보장되므로 unsigned를 써도 문제 없음
        auto [l, r] = ranges[i];

        result = sums[r] - sums[l - 1];

        std::cout << result << "\n";
    }

    return 0;
}