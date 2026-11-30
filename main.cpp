#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <random>

namespace {
	void print_help() {
		std::println("Usage: \"random_picker.exe <your_file>\"\n");
	}
}

int main(int argc, char** argv) {
	constexpr int max_args = 2;
	if (argc != max_args) {
		print_help();
		return 0;
	}
	std::string_view file_path = argv[1];

	std::ifstream file(std::data(file_path));
	if (!file.is_open()) {
		std::println("Error reading file: \"{}\"", file_path);
		return 1;
	}
	std::random_device random_device;
	std::mt19937 generator(random_device());

	std::string line;
	std::string result;
	int count = 0;
	while (std::getline(file, line)) {
		if (line.empty()) {
			continue;
		}
		++count;
		std::uniform_int_distribution<int> dist(1, count);

		if (dist(generator) == 1) {
			result = line;
		}
	}

	std::println("Result: {}", result);

	return 0;
}
