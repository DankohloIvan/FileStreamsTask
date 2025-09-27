#include "Array.h"
#include "Fraction.h"
#include <fstream>
#include <string>

std::string* split(std::string str, char delimiter);
int getNumber(char symbol);
bool isDigit(char c);
bool isNumber(const std::string& str);
int strToInt(const std::string& str);

void Save(const Array<Fraction>& fractions, const std::string& path) {
    std::ofstream file(path);
    if (!file) {
        std::cerr << "Error: cannot open file!\n";
        return;
    }
    for (int i = 0; i < fractions.GetSize(); ++i) {
        const Fraction& f = fractions.GetData()[i];
        file << f.getNumerator() << "/" << f.getDenominator() << "\n";
    }
}

Array<Fraction> Load(const std::string& path) {
    Array<Fraction> fractions;

    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::string* stringFraction = split(line, '/');
        int numerator = strToInt(stringFraction[0]);
        int denumerator = strToInt(stringFraction[1]);
        fractions.Add(Fraction(numerator, denumerator));
    }

    return fractions;
}

int main() {

    // Save

	/*Array<Fraction> fractions;
	fractions.Add(Fraction(1, 2));
	fractions.Add(Fraction(1, 3));


	for (int i = 0; i < fractions.GetSize(); ++i) {
		fractions.GetData()[i].print();
	}

	Save(fractions, "File.txt");*/

    // Load

    Array<Fraction> readedFractions = Load("File.txt");
    for (int i = 0; i < readedFractions.GetSize(); ++i) {
        readedFractions.GetData()[i].print();
    }

	return 0;
}

std::string* split(std::string str, char delimiter) {
    int size = 0;
    for (int i = 0; i < str.length(); ++i) {
        if (str[i] == delimiter) {
            size++;
        }
    }
    std::string temp = "";
    std::string* list = new std::string[++size];
    size = 0;
    for (int i = 0; i < str.length(); ++i) {
        if (str[i] == delimiter) {
            list[size++] = temp;
            temp = "";
            continue;
        }
        temp += str[i];
    }
    list[size++] = temp;
    return list;
}

int getNumber(char symbol) {
    return symbol - '0';
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isNumber(const std::string& str) {
    if (str.empty()) {
        return false;
    }

    int start = 0;
    if (str[0] == '-') {
        if (str.size() == 1) {
            return false;
        }
        start = 1;
    }

    for (int i = start; i < str.size(); ++i) {
        if (!isDigit(str[i])) {
            return false;
        }
    }
    return true;
}

int strToInt(const std::string& str) {
    if (!isNumber(str)) {
        throw std::invalid_argument("Invalid string");
    }

    bool isNegative = (str[0] == '-');
    int start = 0;
    if (isNegative) {
        start = 1;
    }

    int number = 0;
    for (int i = start; i < str.size(); ++i) {
        int digit = getNumber(str[i]);

        if (number > (std::pow(2, sizeof(int) * 8) - 1 - digit) / 10) {
            throw std::out_of_range("Out of int range");
        }

        number = number * 10 + digit;
    }

    if (isNegative) {
        return -number;
    }
    return number;
}