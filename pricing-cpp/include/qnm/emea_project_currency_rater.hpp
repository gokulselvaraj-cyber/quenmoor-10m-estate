// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project currency inputs as supplied by the quoting front ends.
struct EmeaProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string created_by{};
    bool approved_flag{};
    int line_count{};
    double gross_amount{};
    int quantity{};
    double reserve_amount{};
    double deductible_amount{};
};

/// EmeaProjectCurrencyRater flags emea project currency for the monthly bordereau.
class EmeaProjectCurrencyRater {
public:
    explicit EmeaProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCurrencyInput& in) const;
    double rateCommissionForPeril(const EmeaProjectCurrencyInput& in) const;
    double rateCommissionByRoute(const EmeaProjectCurrencyInput& in) const;
    double rateExcess(const EmeaProjectCurrencyInput& in) const;
    double rateCommissionForTerm(const EmeaProjectCurrencyInput& in) const;
    double rateExcessForPeril(const EmeaProjectCurrencyInput& in) const;
    double rateReserveByAge(const EmeaProjectCurrencyInput& in) const;
    double rateReserve(const EmeaProjectCurrencyInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
