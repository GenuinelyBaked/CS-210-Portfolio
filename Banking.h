#ifndef BANKING_BANKING_H_
#define BANKING_BANKING_H_

#include <string>
#include <vector>

struct YearlyResult {
    int year;
    long double endingBalance;
    long double interestEarned;
};

class Investment {
public:
    Investment(long double t_startingAmount, long double t_interestRate,
        int t_years);

    std::vector<YearlyResult> calculate(long double t_monthlyDeposit) const;

private:
    long double m_startingAmount;
    long double m_monthlyRate;
    int m_years;
};

class BankingApp {
public:
    void run() const;

private:
    static std::string readLine(const std::string& t_prompt);

    template <typename Number>
    static Number readNumber(const std::string& t_prompt, Number t_min,
        Number t_max, const std::string& t_message);

    static bool tryAgain();
    static std::string showMoney(long double t_amount);

    static void showReport(const std::string& t_title,
        const std::vector<YearlyResult>& t_results);
};

#endif  // BANKING_BANKING_H_
