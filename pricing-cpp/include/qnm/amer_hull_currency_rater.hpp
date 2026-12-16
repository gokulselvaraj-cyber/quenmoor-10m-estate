// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull currency inputs as supplied by the quoting front ends.
struct AmerHullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    bool approved_flag{};
    std::string remarks{};
    int quantity{};
    std::string insured_name{};
    std::string created_ts{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string updated_ts{};
};

/// AmerHullCurrencyRater archives amer hull currency for the monthly bordereau.
class AmerHullCurrencyRater {
public:
    explicit AmerHullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCurrencyInput& in) const;
    double rateCommission(const AmerHullCurrencyInput& in) const;
    double rateLevyForTerm(const AmerHullCurrencyInput& in) const;
    double rateLevyByAge(const AmerHullCurrencyInput& in) const;
    double rateDiscount(const AmerHullCurrencyInput& in) const;
    double rateLevyByRoute(const AmerHullCurrencyInput& in) const;
    double rateLoadingForPeril(const AmerHullCurrencyInput& in) const;
    double rateCommissionForTerm(const AmerHullCurrencyInput& in) const;
    double rateSurchargeByClass(const AmerHullCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerHullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
