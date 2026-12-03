#include <iostream>
#include <fstream>
#include <string>

static std::string replaceAll(std::string content, std::string s1, std::string s2) {
	std::string result;
	size_t start;
	size_t found;

	start = 0;
	found = content.find(s1, start);
	while (found != std::string::npos) {
		result += content.substr(start, found - start);
		result += s2;
		start = found + s1.length();
		found = content.find(s1, start);
	}
	result += content.substr(start);
	return result;
}

int main(int argc, char **argv) {
	std::string filename;
	std::string content;
	std::string line;

	// std::cout << replaceAll("hello world", "world", "there") << std::endl;	// hello there
	// std::cout << replaceAll("a a a", "a", "b") << std::endl;			// b b b
	// std::cout << replaceAll("xyxy", "y", "yy") << std::endl;			// xyyxyy
	// std::cout << replaceAll("aa", "a", "aa") << std::endl;			// aaaa
	// std::cout << replaceAll("hello", "e", "") << std::endl;			// hllo
	// std::cout << replaceAll("aaa", "aa", "b") << std::endl;			// ba
	// std::cout << replaceAll("abmidab", "ab", "X") << std::endl;		// XmidX
	// std::cout << replaceAll("nothing here", "zzz", "y") << std::endl;	// nothing here

	if (argc != 4) {
		std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
		return 1;
	}
	filename = argv[1];
	if (std::string(argv[2]).empty()) {
		std::cerr << "Error: s1 must not be empty" << std::endl;
		return 1;
	}

	std::ifstream infile(filename.c_str());
	if (!infile.is_open()) {
		std::cerr << "Error: cannot open " << filename << std::endl;
		return 1;
	}
	while (std::getline(infile, line)) {
		content += line;
		if (!infile.eof())
			content += "\n";
	}
	if (infile.bad()) {
		std::cerr << "Error: cannot read " << filename << std::endl;
		return 1;
	}
	infile.close();

	std::ofstream outfile((filename + ".replace").c_str());
	if (!outfile.is_open()) {
		std::cerr << "Error: cannot create " << filename << ".replace" << std::endl;
		return 1;
	}
	outfile << replaceAll(content, argv[2], argv[3]);
	outfile.close();
	if (outfile.fail()) {
		std::cerr << "Error: cannot write " << filename << ".replace" << std::endl;
		return 1;
	}
	return 0;
}
