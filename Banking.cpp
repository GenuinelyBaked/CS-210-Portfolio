#include "Banking.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

constexpr int MONTHS_PER_YEAR = 12;
constexpr int MAX_YEARS = 1000;

class InputClosed {};

Investment::Investment(long double t_startingAmount, long double t_interestRate,
    int t_years)
    : m_startingAmount(t_startingAmount),
    m_monthlyRate(t_interestRate / 100.0L / MONTHS_PER_YEAR),
    m_years(t_years) {
}

std::vector<YearlyResult> Investment::calculate(long double t_monthlyDeposit) const {
    std::vector<YearlyResult> results;
    long double balance = m_startingAmount;

    for (int year = 1; year <= m_years; ++year) {
        long double interestEarned = 0.0L;

        for (int month = 1; month <= MONTHS_PER_YEAR; ++month) {
            // Put the deposit in first, then figure out the interest.
            const long double total = balance + t_monthlyDeposit;
            const long double monthlyInterest = total * m_monthlyRate;

            // This month's ending balance is where next month starts.
            balance = total + monthlyInterest;
            if (!std::isfinite(balance)) {
                throw std::overflow_error(
                    "The balance got too big. Try smaller numbers.");
            }

            interestEarned += monthlyInterest;
        }

        // Save the balance and how much it earned that year.
        results.push_back({ year, balance, interestEarned });
    }

    return results;
}

std::string BankingApp::readLine(const std::string& t_prompt) {
    std::cout << t_prompt;
    std::string line;

    if (!std::getline(std::cin, line)) {
        throw InputClosed{};
    }

    return line;
}

template <typename Number>
Number BankingApp::readNumber(const std::string& t_prompt, Number t_min,
    Number t_max, const std::string& t_message) {
    while (true) {
        std::istringstream input(readLine(t_prompt));
        Number value{};
        char extra{};

        // Read the whole line so something like 50abc gets kicked back.
        if (input >> value && !(input >> extra) &&
            std::isfinite(value) && value >= t_min && value <= t_max) {
            return value;
        }

        std::cout << t_message << '\n';
    }
}

bool BankingApp::tryAgain() {
    while (true) {
        std::istringstream input(readLine("\nTry another investment? (Y/N): "));
        char answer{};
        char extra{};

        if (input >> answer && !(input >> extra)) {
            if (answer == 'Y' || answer == 'y') {
                return true;
            }

            if (answer == 'N' || answer == 'n') {
                return false;
            }
        }

        std::cout << "Enter Y or N.\n";
    }
}

std::string BankingApp::showMoney(long double t_amount) {
    std::ostringstream money;
    money << '$';

    // Round the money when we print it so the math keeps the full amount.
    if (t_amount >= 1.0e16L) {
        money << std::scientific << std::setprecision(6);
    }
    else {
        money << std::fixed << std::setprecision(2);
    }

    money << t_amount;
    return money.str();
}

void BankingApp::showReport(const std::string& t_title,
    const std::vector<YearlyResult>& t_results) {
    std::cout << '\n' << t_title << '\n'
        << std::string(58, '=') << '\n'
        << std::left << std::setw(6) << "Year"
        << std::right << std::setw(22) << "Year End Balance"
        << std::setw(27) << "Year End Earned Interest" << '\n';

    for (const YearlyResult& result : t_results) {
        std::cout << std::left << std::setw(6) << result.year
            << std::right << std::setw(22) << showMoney(result.endingBalance)
            << std::setw(27) << showMoney(result.interestEarned) << '\n';
    }
}

void BankingApp::run() const {
    constexpr long double MIN_POSITIVE =
        std::numeric_limits<long double>::denorm_min();
    constexpr long double MAX_AMOUNT =
        std::numeric_limits<long double>::max();

    try {
        do {
            std::cout << "\n========== Airgead Banking ==========\n"
                << "              Data Input\n\n";

            const long double startingAmount = readNumber(
                "Initial Investment Amount ($): ", MIN_POSITIVE, MAX_AMOUNT,
                "Enter a starting amount greater than zero.");

            const long double monthlyDeposit = readNumber(
                "Monthly Deposit ($): ", MIN_POSITIVE, MAX_AMOUNT,
                "Enter a monthly deposit greater than zero.");

            const long double interestRate = readNumber(
                "Annual Interest (%) Compounded Monthly: ", 0.0L, MAX_AMOUNT,
                "Enter zero or a positive interest rate.");

            const int years = readNumber(
                "Number of Years: ", 1, MAX_YEARS,
                "Enter a whole number from 1 to 1000.");

            readLine("\nPress Enter to continue...");

            try {
                const Investment investment(startingAmount, interestRate, years);

                // Run it once with no deposits and again with their deposit.
                const auto withoutDeposits = investment.calculate(0.0L);
                const auto withDeposits = investment.calculate(monthlyDeposit);

                showReport("Balance and Interest Without Additional Monthly Deposits",
                    withoutDeposits);
                showReport("Balance and Interest With Additional Monthly Deposits",
                    withDeposits);
            }
            catch (const std::overflow_error& error) {
                std::cout << '\n' << error.what() << '\n';
            }
        } while (tryAgain());
    }
    catch (const InputClosed&) {
        std::cout << '\n';
    }
}

int main() {
    const BankingApp app;
    app.run();
    return 0;
}
