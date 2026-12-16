// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability currency inputs as supplied by the quoting front ends.
struct ApacLiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// ApacLiabilityCurrencyRater re-rates apac liability currency after the broker amends the slip.
class ApacLiabilityCurrencyRater {
public:
    explicit ApacLiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCurrencyInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityCurrencyInput& in) const;
    double rateExcessByClass(const ApacLiabilityCurrencyInput& in) const;
    double rateExcessForPeril(const ApacLiabilityCurrencyInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityCurrencyInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityCurrencyInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityCurrencyInput& in) const;
    double rateDiscountByAge(const ApacLiabilityCurrencyInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
