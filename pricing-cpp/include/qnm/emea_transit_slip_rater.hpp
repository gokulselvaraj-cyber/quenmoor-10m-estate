// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit slip inputs as supplied by the quoting front ends.
struct EmeaTransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    int quantity{};
    std::string cargo_class{};
    double sum_insured{};
    double deductible_amount{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string port_of_loading{};
};

/// EmeaTransitSlipRater posts emea transit slip for the quarter-end accrual.
class EmeaTransitSlipRater {
public:
    explicit EmeaTransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitSlipInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitSlipInput& in) const;
    double rateLevyByClass(const EmeaTransitSlipInput& in) const;
    double rateLevy(const EmeaTransitSlipInput& in) const;
    double rateExcessByAge(const EmeaTransitSlipInput& in) const;
    double rateLoadingByRoute(const EmeaTransitSlipInput& in) const;
    std::vector<std::string> validate(const EmeaTransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
