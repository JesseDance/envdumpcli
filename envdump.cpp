#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> //getenv
#include <sstream> //stringstream

std::string detectOS() {
#ifdef _WIN32
	return "Windows";
#elif __linux__
	return "Linux";
#elif __APPLE__
	return "macOS";
#else
	return "Unknown";
#endif
}

std::string getEnvVar(const std::string& name) {
	const char* value = std::getenv(name.c_str());
	if(value == nullptr) {
		return "";
	}
	return std::string(value);
}

std::vector<std::string> splitPath(const std::string& pathValue) {
	std::vector<std::string> parts;

#ifdef _WIN32
	const char delimiter = ';';
#else
	const char delimiter = ':';
#endif

	std::stringstream ss(pathValue);
	std::string item;

	while(std::getline(ss, item, delimiter)) {
		if(!item.empty()) {
			parts.push_back(item);
		}
	}

	return parts;
}


int main(int argc, char** argv) {
	std::cout << "=== Environment Dump ===\n";

	std::cout << "--- System ---\n";
	std::cout << "OS: " << detectOS() << "\n";

	std::cout << "--- Environment ---\n";

#ifdef _WIN32
	std::cout << "USERNAME: " << getEnvVar("USERNAME") << "\n";
#else
	std::cout << "USER: " << getEnvVar("USER") << "\n";
#endif

	std::string pathValue = getEnvVar("PATH");
	std::cout << "PATH:\n";

	auto pathEntries = splitPath(pathValue);
	for(const auto& entry : pathEntries) {
		std::cout << "  " << entry << "\n";
	}
	
	return 0;
}