// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker port inputs as supplied by the quoting front ends.
struct AmerBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string settlement_date{};
    double gross_amount{};
    std::string effective_date{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string voyage_ref{};
    int quantity{};
    double rate_pct{};
    std::string cargo_class{};
    bool approved_flag{};
};

/// AmerBrokerPortRater loads amer broker port after the broker amends the slip.
class AmerBrokerPortRater {
public:
    explicit AmerBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerPortInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerPortInput& in) const;
    double rateReserveByAge(const AmerBrokerPortInput& in) const;
    double rateLevyByClass(const AmerBrokerPortInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerPortInput& in) const;
    double rateLevy(const AmerBrokerPortInput& in) const;
    double rateReserveByRoute(const AmerBrokerPortInput& in) const;
    double rateExcessByAge(const AmerBrokerPortInput& in) const;
    std::vector<std::string> validate(const AmerBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
