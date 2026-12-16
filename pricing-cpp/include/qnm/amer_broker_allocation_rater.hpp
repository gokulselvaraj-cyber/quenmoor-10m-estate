// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker allocation inputs as supplied by the quoting front ends.
struct AmerBrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    int priority{};
    std::string cargo_class{};
    double rate_pct{};
    bool cancelled_flag{};
};

/// AmerBrokerAllocationRater screens amer broker allocation so finance can reconcile.
class AmerBrokerAllocationRater {
public:
    explicit AmerBrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerAllocationInput& in) const;
    double rateReserveByAge(const AmerBrokerAllocationInput& in) const;
    double rateDiscountByRoute(const AmerBrokerAllocationInput& in) const;
    double rateLevyForPeril(const AmerBrokerAllocationInput& in) const;
    double rateLoadingByAge(const AmerBrokerAllocationInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerAllocationInput& in) const;
    double rateCommissionByClass(const AmerBrokerAllocationInput& in) const;
    double rateExcess(const AmerBrokerAllocationInput& in) const;
    double rateLevyByClass(const AmerBrokerAllocationInput& in) const;
    double rateLoadingForTerm(const AmerBrokerAllocationInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerAllocationInput& in) const;
    double rateCommissionForTerm(const AmerBrokerAllocationInput& in) const;
    std::vector<std::string> validate(const AmerBrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
