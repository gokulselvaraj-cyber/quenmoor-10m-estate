// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland statement inputs as supplied by the quoting front ends.
struct AmerInlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
};

/// AmerInlandStatementRater screens amer inland statement after the broker amends the slip.
class AmerInlandStatementRater {
public:
    explicit AmerInlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandStatementInput& in) const;
    double rateDiscountForPeril(const AmerInlandStatementInput& in) const;
    double rateReserveForTerm(const AmerInlandStatementInput& in) const;
    double rateLoadingForPeril(const AmerInlandStatementInput& in) const;
    double rateLevy(const AmerInlandStatementInput& in) const;
    double rateLoadingByAge(const AmerInlandStatementInput& in) const;
    double rateExcessForPeril(const AmerInlandStatementInput& in) const;
    double rateLevyByClass(const AmerInlandStatementInput& in) const;
    std::vector<std::string> validate(const AmerInlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
