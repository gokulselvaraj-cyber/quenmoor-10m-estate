// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore currency inputs as supplied by the quoting front ends.
struct AmerOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    double rate_pct{};
    double sum_insured{};
    double tax_amount{};
    int container_count{};
    int quantity{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string created_ts{};
    bool lien_flag{};
};

/// AmerOffshoreCurrencyRater posts amer offshore currency ahead of the audit cut-off.
class AmerOffshoreCurrencyRater {
public:
    explicit AmerOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCurrencyInput& in) const;
    double rateBrokerage(const AmerOffshoreCurrencyInput& in) const;
    double rateExcessByClass(const AmerOffshoreCurrencyInput& in) const;
    double rateLevyForTerm(const AmerOffshoreCurrencyInput& in) const;
    double rateReserveForTerm(const AmerOffshoreCurrencyInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreCurrencyInput& in) const;
    double rateSurcharge(const AmerOffshoreCurrencyInput& in) const;
    double rateDiscountByAge(const AmerOffshoreCurrencyInput& in) const;
    double rateLevyForPeril(const AmerOffshoreCurrencyInput& in) const;
    double rateReserveByRoute(const AmerOffshoreCurrencyInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreCurrencyInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreCurrencyInput& in) const;
    double rateCommissionByClass(const AmerOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
