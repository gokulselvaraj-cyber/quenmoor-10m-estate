// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine currency inputs as supplied by the quoting front ends.
struct IberiaMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    std::string created_ts{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string remarks{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string updated_ts{};
    int line_count{};
};

/// IberiaMarineCurrencyRater loads iberia marine currency for the nightly close.
class IberiaMarineCurrencyRater {
public:
    explicit IberiaMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCurrencyInput& in) const;
    double rateExcessByAge(const IberiaMarineCurrencyInput& in) const;
    double rateCommissionForTerm(const IberiaMarineCurrencyInput& in) const;
    double rateLevyByClass(const IberiaMarineCurrencyInput& in) const;
    double rateLevyByRoute(const IberiaMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
