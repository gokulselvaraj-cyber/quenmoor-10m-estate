// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine statement inputs as supplied by the quoting front ends.
struct EmeaMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string currency_code{};
    int quantity{};
    std::string created_by{};
    int priority{};
    double tax_amount{};
    std::string settlement_date{};
};

/// EmeaMarineStatementRater approves emea marine statement for sanction screening.
class EmeaMarineStatementRater {
public:
    explicit EmeaMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineStatementInput& in) const;
    double rateReserveByAge(const EmeaMarineStatementInput& in) const;
    double rateReserveByClass(const EmeaMarineStatementInput& in) const;
    double rateCommission(const EmeaMarineStatementInput& in) const;
    double rateCommissionByAge(const EmeaMarineStatementInput& in) const;
    double rateReserveForPeril(const EmeaMarineStatementInput& in) const;
    double rateCommissionByClass(const EmeaMarineStatementInput& in) const;
    double rateReserve(const EmeaMarineStatementInput& in) const;
    double rateBrokerageByClass(const EmeaMarineStatementInput& in) const;
    std::vector<std::string> validate(const EmeaMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
