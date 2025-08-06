#pragma once
#include <string>

struct Pair {
	std::string url;
	std::string desc;
};

// Updated function signature with proper error handling
struct Pair run_app(int r, int g, int b);