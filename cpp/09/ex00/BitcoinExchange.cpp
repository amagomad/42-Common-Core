#include "BitcoinExchange.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {
	loadDatabase("data.csv");
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string &dbPath) {
	std::ifstream file(dbPath.c_str());
	if (!file)
		throw std::runtime_error("Error: could not open database.");

	std::string line;
	if (!std::getline(file, line))
		return ;

	while (std::getline(file, line)) {
		if (line.empty())
			continue ;
		std::istringstream iss(line);
		std::string date;
		std::string rateStr;
		if (!std::getline(iss, date, ','))
			continue ;
		if (!std::getline(iss, rateStr))
			continue ;
		date = trim(date);
		rateStr = trim(rateStr);
		if (!parseDate(date))
			continue ;
		char *end = 0;
		double rate = std::strtod(rateStr.c_str(), &end);
		if (end == rateStr.c_str() || *end != '\0')
			continue ;
		m_rates[date] = rate;
	}
}

void BitcoinExchange::processFile(const std::string &inputPath) const {
	std::ifstream file(inputPath.c_str());
	if (!file) {
		std::cout << "Error: could not open file." << std::endl;
		return ;
	}

	std::string line;
	bool firstLine = true;
	while (std::getline(file, line)) {
		if (line.empty())
			continue ;
		if (firstLine) {
			firstLine = false;
			if (line == "date | value")
				continue ;
		}
		evaluateLine(line);
	}
}

void BitcoinExchange::evaluateLine(const std::string &line) const {
	std::string::size_type pipePos = line.find('|');
	if (pipePos == std::string::npos) {
		std::cout << "Error: bad input => " << line << std::endl;
		return ;
	}

	std::string date = trim(line.substr(0, pipePos));
	std::string valueStr = trim(line.substr(pipePos + 1));

	if (!parseDate(date)) {
		std::cout << "Error: bad input => " << line << std::endl;
		return ;
	}

	double value = 0.0;
	if (!parseValue(valueStr, line, value))
		return ;

	std::map<std::string, double>::const_iterator it = m_rates.lower_bound(date);
	if (it == m_rates.end() || it->first != date) {
		if (it == m_rates.begin()) {
			std::cout << "Error: bad input => " << line << std::endl;
			return ;
		}
		--it;
	}

	double result = value * it->second;
	std::cout << date << " => " << value << " = " << result << std::endl;
}

bool BitcoinExchange::parseDate(const std::string &date) const {
	if (date.size() != 10)
		return false;
	if (date[4] != '-' || date[7] != '-')
		return false;
	for (std::string::size_type i = 0; i < date.size(); ++i) {
		if (i == 4 || i == 7)
			continue ;
		if (date[i] < '0' || date[i] > '9')
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12)
		return false;

	int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
	bool leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
	if (leap)
		daysInMonth[1] = 29;

	if (day < 1 || day > daysInMonth[month - 1])
		return false;

	return true;
}

bool BitcoinExchange::parseValue(const std::string &valueStr, const std::string &line, double &value) const {
	if (valueStr.empty()) {
		std::cout << "Error: bad input => " << line << std::endl;
		return false;
	}

	char *end = 0;
	value = std::strtod(valueStr.c_str(), &end);
	if (end == valueStr.c_str() || *end != '\0') {
		std::cout << "Error: bad input => " << line << std::endl;
		return false;
	}
	if (value < 0) {
		std::cout << "Error: not a positive number." << std::endl;
		return false;
	}
	if (value > 1000) {
		std::cout << "Error: too large a number." << std::endl;
		return false;
	}
	return true;
}

std::string BitcoinExchange::trim(const std::string &s) const {
	std::string::size_type start = 0;
	while (start < s.size() && (s[start] == ' ' || s[start] == '\t'))
		++start;
	std::string::size_type end = s.size();
	while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t'))
		--end;
	return s.substr(start, end - start);
}
