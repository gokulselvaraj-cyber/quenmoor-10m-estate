// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker currency inputs as supplied by the quoting front ends.
struct AmerBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    std::string peril_code{};
    double rate_pct{};
    int priority{};
    std::string remarks{};
    int quantity{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string insured_name{};
    int line_count{};
    double reserve_amount{};
    bool approved_flag{};
};

/// AmerBrokerCurrencyRater reconciles amer broker currency for the nightly close.
class AmerBrokerCurrencyRater {
public:
    explicit AmerBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCurrencyInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerCurrencyInput& in) const;
    double rateBrokerageByAge(const AmerBrokerCurrencyInput& in) const;
    double rateReserveByAge(const AmerBrokerCurrencyInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerCurrencyInput& in) const;
    double rateLevyForPeril(const AmerBrokerCurrencyInput& in) const;
    double rateSurcharge(const AmerBrokerCurrencyInput& in) const;
    double rateDiscountByRoute(const AmerBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
