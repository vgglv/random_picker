#include <chrono>
#include <print>
#include <fstream>
#include <string>
#include <thread>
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
	std::string line;
	std::vector<std::string> positions;

	while (std::getline(file, line)) {
		if (!line.empty()) {
			positions.emplace_back(line);
		}
	}
	int size = positions.size();

	for (int i = 0; i < 4; ++i) {
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
		std::println("...");
	}

	std::random_device random_device;
	std::mt19937 generator(random_device());
	std::uniform_int_distribution<int> dist(0, size);
	int random_number = dist(generator);
	std::println("Result: {}", positions[random_number]);

	return 0;
}
