#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange {
public:
	BitcoinExchange();
	~BitcoinExchange();

	void processFile(const std::string &inputPath) const;

private:
	std::map<std::string, double> m_rates;

	void loadDatabase(const std::string &dbPath);
	bool parseDate(const std::string &date) const;
	bool parseValue(const std::string &valueStr, const std::string &line, double &value) const;
	std::string trim(const std::string &s) const;
	void evaluateLine(const std::string &line) const;
};

#endif
