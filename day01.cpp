// day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <numeric>
#include <vector>

// input file
const std::string INPUT_FILE{ "input.txt" };
const std::string TEST_FILE{ "test.txt" };

std::map<int, int> file_to_map(const std::string& file_path) {
	std::ifstream data{ file_path };
	std::map<int, int> number_counts;

	char c;
	int n{ 0 };

	while (data >> std::noskipws >> c) {
		if (c == '\n') {
			number_counts[n] += 1;
			n = 0;
			continue;
		}
		
		n *= 10;
		n += c - '0';
	}

	number_counts[n] += 1;

	return number_counts;
}

std::vector<std::pair<int, int>> map_to_vector(const std::map<int, int>& map) {
	std::vector<std::pair<int, int>> vec;
	for (const auto& [k, v] : map) {
		vec.emplace_back(std::make_pair(k, v));
	}
	return vec;
}



int main()
{
	// read file to map
	std::map<int, int> counts{ file_to_map(INPUT_FILE) };

	// read number counts to a vector

	std::vector<std::pair<int, int>> counts_list(map_to_vector(counts));

	// sort the vector by count value

	std::sort(counts_list.begin(), counts_list.end(), [](std::pair<int, int> a, std::pair<int, int> b) {
		return a.second > b.second;
		});

	auto multiply_by_first = [](int a, std::pair<int, int> b) {
		return a * b.first;
		};

	// accumulate on the first 3
	int part_1{ std::accumulate(counts_list.begin(), counts_list.begin() + 3, 1, multiply_by_first) };

	std::cout << "Part 1: " << part_1;

	int part_2{ std::accumulate(counts_list.rbegin(), counts_list.rbegin() + 3, 1, multiply_by_first) };

	std::cout << "Part 2: " << part_2;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
