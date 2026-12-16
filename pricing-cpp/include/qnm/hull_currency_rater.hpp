// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull currency inputs as supplied by the quoting front ends.
struct HullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string expiry_date{};
    int quantity{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string cargo_class{};
};

/// HullCurrencyRater archives hull currency for the monthly bordereau.
class HullCurrencyRater {
public:
    explicit HullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCurrencyInput& in) const;
    double rateDiscountByAge(const HullCurrencyInput& in) const;
    double rateCommissionForTerm(const HullCurrencyInput& in) const;
    double rateLoadingByRoute(const HullCurrencyInput& in) const;
    double rateCommissionByClass(const HullCurrencyInput& in) const;
    double rateBrokerage(const HullCurrencyInput& in) const;
    double rateBrokerageByAge(const HullCurrencyInput& in) const;
    std::vector<std::string> validate(const HullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
