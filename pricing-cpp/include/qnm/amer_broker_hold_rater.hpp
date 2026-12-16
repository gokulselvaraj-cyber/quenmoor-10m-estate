// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker hold inputs as supplied by the quoting front ends.
struct AmerBrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    std::string currency_code{};
    double rate_pct{};
    int container_count{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string status_code{};
};

/// AmerBrokerHoldRater posts amer broker hold for the nightly close.
class AmerBrokerHoldRater {
public:
    explicit AmerBrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerHoldInput& in) const;
    double rateBrokerageByClass(const AmerBrokerHoldInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerHoldInput& in) const;
    double rateReserveByAge(const AmerBrokerHoldInput& in) const;
    double rateCommissionByAge(const AmerBrokerHoldInput& in) const;
    double rateCommission(const AmerBrokerHoldInput& in) const;
    double rateSurchargeByAge(const AmerBrokerHoldInput& in) const;
    double rateLevyByAge(const AmerBrokerHoldInput& in) const;
    double rateLevyByRoute(const AmerBrokerHoldInput& in) const;
    double rateLevyForPeril(const AmerBrokerHoldInput& in) const;
    double rateExcessByAge(const AmerBrokerHoldInput& in) const;
    double rateLevy(const AmerBrokerHoldInput& in) const;
    double rateSurcharge(const AmerBrokerHoldInput& in) const;
    std::vector<std::string> validate(const AmerBrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
