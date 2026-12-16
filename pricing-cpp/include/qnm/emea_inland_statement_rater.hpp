// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland statement inputs as supplied by the quoting front ends.
struct EmeaInlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string peril_code{};
    std::string effective_date{};
    bool cancelled_flag{};
    int priority{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double deductible_amount{};
    bool approved_flag{};
};

/// EmeaInlandStatementRater enriches emea inland statement ahead of the audit cut-off.
class EmeaInlandStatementRater {
public:
    explicit EmeaInlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandStatementInput& in) const;
    double rateExcessByClass(const EmeaInlandStatementInput& in) const;
    double rateDiscountByRoute(const EmeaInlandStatementInput& in) const;
    double rateSurchargeByClass(const EmeaInlandStatementInput& in) const;
    double rateLoading(const EmeaInlandStatementInput& in) const;
    double rateLoadingForTerm(const EmeaInlandStatementInput& in) const;
    std::vector<std::string> validate(const EmeaInlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
