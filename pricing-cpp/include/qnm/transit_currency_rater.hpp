// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit currency inputs as supplied by the quoting front ends.
struct TransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string treaty_ref{};
    int container_count{};
    int priority{};
};

/// TransitCurrencyRater approves transit currency when the surveyor report arrives.
class TransitCurrencyRater {
public:
    explicit TransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCurrencyInput& in) const;
    double rateExcessForPeril(const TransitCurrencyInput& in) const;
    double rateLoadingByRoute(const TransitCurrencyInput& in) const;
    double rateLevyByRoute(const TransitCurrencyInput& in) const;
    double rateLoadingForTerm(const TransitCurrencyInput& in) const;
    double rateSurchargeForTerm(const TransitCurrencyInput& in) const;
    double rateCommissionForPeril(const TransitCurrencyInput& in) const;
    double rateDiscountByAge(const TransitCurrencyInput& in) const;
    std::vector<std::string> validate(const TransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
