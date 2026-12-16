// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo currency inputs as supplied by the quoting front ends.
struct AmerCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    double tax_amount{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string remarks{};
    double gross_weight_kg{};
    int priority{};
    std::string created_ts{};
    std::string updated_ts{};
};

/// AmerCargoCurrencyRater screens amer cargo currency before it reaches the ledger.
class AmerCargoCurrencyRater {
public:
    explicit AmerCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCurrencyInput& in) const;
    double rateSurchargeByAge(const AmerCargoCurrencyInput& in) const;
    double rateLoadingByClass(const AmerCargoCurrencyInput& in) const;
    double rateBrokerageByAge(const AmerCargoCurrencyInput& in) const;
    double rateLevyForTerm(const AmerCargoCurrencyInput& in) const;
    double rateBrokerageForTerm(const AmerCargoCurrencyInput& in) const;
    double rateDiscountForPeril(const AmerCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
