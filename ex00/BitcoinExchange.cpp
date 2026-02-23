#include "BitcoinExchange.hpp"

static int     CreatePriceDB(std::string input, std::map<Date, float> &db);
static void    ProcessLine(std::string line, std::map<Date, float> &db);

int btc(int argc, char *argv[])
{
    std::map<Date, float>   db;
    std::string             line;

    if (CreatePriceDB("data.csv", db))
        return 1;
    if (argc != 2)
    {
        std::cerr << "this program takes 1 argument: the path to an input file to evaluate!" << std::endl;
        return 1;
    }
    std::ifstream input(argv[1]);
    if (!input)
    {
        std::cerr << "could not open the file" << std::endl;
        return 1;
    }
    std::getline(input, line); // skip header
    while (std::getline(input, line))
    {
        ProcessLine(line, db);
    }
    return 0;
}

static int   CreatePriceDB(std::string input, std::map<Date, float> &db)
{
    std::ifstream prices_db(input.c_str());
    if (!prices_db)
    {
        std::cerr << "price database missing or protected" << std::endl;
        return 1;
    }
    std::string line;
    Date date;
    float price;
    std::getline(prices_db, line); // skip the header
    while (std::getline(prices_db, line))
    {
        date.year  = (line[0] - '0') * 1000 + (line[1] - '0') * 100
                   + (line[2] - '0') * 10   + (line[3] - '0');
        date.month = (line[5] - '0') * 10   + (line[6] - '0');
        date.day   = (line[8] - '0') * 10   + (line[9] - '0');
        price      = ::atof(&line[11]);
        db[date]   = price;
    }
    return 0;
}

static void    ProcessLine(std::string line, std::map<Date, float> &db)
{
    Date    date;

    if (sscanf(line.c_str(), "%d-%d-%d", &date.year, &date.month, &date.day) != 3)
    {
        std::cout << "wrong time (format)" << std::endl;
        return;
    }
    if (line.size() < 13 || line.substr(10, 3) != " | ")
    {
        std::cout << "wrong format" << std::endl;
        return;
    }
    char *end;
    float value = ::strtod(&line[13], &end);
    if (!end || value < 0 || value > 1000)
    {
        std::cout << "wrong value" << std::endl;
        return;
    }
    std::map<Date, float>::iterator it = db.lower_bound(date);
    if (it != db.begin() && (it == db.end() || date < it->first))
        --it;
    std::cout << date.year << '-' << date.month << '-' << date.day;
    std::cout << " => " << value << " = ";
    std::cout << value * it->second << std::endl;
}
