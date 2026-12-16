// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability currency inputs as supplied by the quoting front ends.
struct AmerLiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string voyage_ref{};
    bool approved_flag{};
    double gross_amount{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string currency_code{};
    std::string contact_email{};
    std::string port_of_loading{};
    double net_amount{};
    double sum_insured{};
};

/// AmerLiabilityCurrencyRater extracts amer liability currency for the claims handler queue.
class AmerLiabilityCurrencyRater {
public:
    explicit AmerLiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCurrencyInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityCurrencyInput& in) const;
    double rateDiscountByClass(const AmerLiabilityCurrencyInput& in) const;
    double rateLevyByClass(const AmerLiabilityCurrencyInput& in) const;
    double rateLevyByRoute(const AmerLiabilityCurrencyInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityCurrencyInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityCurrencyInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityCurrencyInput& in) const;
    double rateExcessByAge(const AmerLiabilityCurrencyInput& in) const;
    double rateCommission(const AmerLiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
