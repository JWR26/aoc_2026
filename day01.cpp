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
	// read file to map with number as keys, and counts as values
	std::map<int, int> counts{ file_to_map(INPUT_FILE) };

	// convert map to list for sorting
	std::vector<std::pair<int, int>> counts_list(map_to_vector(counts));

	// sort the vector by count value, highest first
	auto highest_count = [](std::pair<int, int> a, std::pair<int, int> b) {
		return a.second > b.second;
		};

	std::sort(counts_list.begin(), counts_list.end(), highest_count);

	auto multiply_by_first = [](int a, std::pair<int, int> b) {
		return a * b.first;
		};

	// accumulate on the first 3
	int part_1{ std::accumulate(counts_list.begin(), counts_list.begin() + 3, 1, multiply_by_first) };

	std::cout << "Part 1: " << part_1;

	// accumulate on the last 3
	int part_2{ std::accumulate(counts_list.rbegin(), counts_list.rbegin() + 3, 1, multiply_by_first) };

	std::cout << "Part 2: " << part_2;
}
