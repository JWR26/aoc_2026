#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

const std::string INPUT_FILE{ "input.txt" };
const std::string TEST_FILE{ "test.txt" };

const std::unordered_map<char, int> WAYPOINTS{
    { 'r', 1 },
    { 'o', 2 },
    { 'y', 3 },
    { 'g', 4 },
    { 'b', 5 },
    { 'v', 6 },
};


std::string get_programme(const std::string& file_path) {
    std::ifstream data{ file_path };
    std::ostringstream ss;
    ss << data.rdbuf();
    return ss.str();
}


int run_programme(const std::string& programme) {
    char current{ 'r' };
    int distance{ 0 };

    for (const char& next : programme) {
        if (current == next) {
            distance += WAYPOINTS.size();
            continue;
        }

        distance += (WAYPOINTS.at(next) - WAYPOINTS.at(current) + WAYPOINTS.size()) % WAYPOINTS.size();
        current = next;
    }

    return distance;
}

std::string rearrange_programme(std::string programme) {
    return programme;
}

int main()
{
    std::string programme{ get_programme(TEST_FILE) };

    std::cout << run_programme(programme) << std::endl;

    std::string longest_programme{ rearrange_programme(programme) };
    std::cout << longest_programme;
    std::cout << run_programme(longest_programme) << std::endl;
}

