#include <iostream>
#include <vector>
#include <utility>
#include <ranges>
#include <array>
#include <cmath>

constexpr int MIN_TEST_CASE_COUNT = 1;
constexpr int MAX_TEST_CASE_COUNT = 2147483647; // 보통 numeric_limits 등을 쓰는 게 좋은데, 백준에서 잘 안 받아서 그냥 int max 값 긁어서 적어둠

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	int nTestCase = 0;
	std::vector<std::pair<int, int>> cases;

	try {
		std::cin >> nTestCase;
		if (nTestCase < MIN_TEST_CASE_COUNT || nTestCase > MAX_TEST_CASE_COUNT)
			throw std::string("Error wrong test case count");

		cases.reserve(nTestCase);

		for (auto i : std::ranges::views::iota(0, nTestCase))
		{
			int x, y;
			std::cin >> x >> y;
			if (x >= y)
				throw std::string("Error 'x' is need to less than 'y'\n");

			cases.emplace_back(x, y);
		}
	}
	catch(std::exception& e)
	{
		std::cout << e.what();
		return -1;
	}
	catch (...)
	{
		std::cout << "Error unknown\n";

		return -1;
	}

	//for (auto [start, goal] : cases)
	//{
	//	using Node = std::pair<int, int>;
	//	std::vector<Node> nexts;

	//	int curr = start + 1; // start == goal 인 경우는 없기에 무조건 최소 1번의 이동이 일어남
	//	int frontOfGoal = goal - 1;
	//	int nCount = 1; 
	//	
	//	constexpr static std::array<int, 3> movements = { -1, 0, 1 };

	//	if (curr == goal) // 이미 최초 이동만으로 목표에 도달했다면 출력으로 이동
	//		goto Find;

	//	nexts.reserve(3);
	//	nexts.emplace_back(curr, 1); // 이미 최초 이동이 일어났으며 다음 이동 가능한 경우를 초기값으로 세팅

	//	while (!nexts.empty()) // curr == goal 이 참인 경우는 최초 이동만으로 목적지에 도착한 경우
	//	{
	//		auto [curr, baseMoveValue] = nexts.back();
	//		nexts.pop_back();

	//		++nCount;

	//		for (auto& movement : movements) // 기준 이동값을 토대로 3 경우에 대한 이동을 고려
	//		{
	//			int moveValue = baseMoveValue + movement;
	//			int next = curr + moveValue;
	//			if (next == frontOfGoal) // 이 이동이 목표의 바로 앞이라면 count 증가 후 출력으로 이동
	//			{
	//				++nCount;
	//				goto Find;
	//			}
	//			if(moveValue > 0) // 0보다 큰 이동만이 의미가 있으므로
	//				nexts.emplace_back(next, moveValue);
	//		}
	//	}

	//	Find:
	//	std::cout << nCount << "\n";
	//}
	//

	for (auto [start, goal] : cases)
	{
		int distance = goal - start;

		int k = static_cast<int>(std::sqrt(distance)); // 정수 부분만 사용 

		int count = 0;

		if (distance == pow(k, 2)) // d == k^2 라면 1 씩 증가하다 K를 찍고 1 씩 감소하며 내려오는 형태만이 최적 경우
			count = 2 * k - 1;
		else if (pow(k, 2) < distance && distance <= pow(k, 2) + k) // k^2 < d < k^2 + k 범위에선 k를 찍고 한 번 더 k를 쓰게하여 k 값 만큼에 대해선 2k로 최적 경우를 만들 수 있음
			count = 2 * k;
		else if (pow(k, 2) + k < distance && distance < pow(k + 1, 2)) // 그 외 이어지는 모든 범위에선 k+1 일 때와 같은 값을 가짐. 2 * (k + 1) - 1 == 2 * k + 1
			count = 2 * k + 1;

		std::cout << count << "\n";
	}

	return 0;
}