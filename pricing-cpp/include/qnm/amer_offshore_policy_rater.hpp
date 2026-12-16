// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore policy inputs as supplied by the quoting front ends.
struct AmerOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string created_by{};
    double tax_amount{};
};

/// AmerOffshorePolicyRater re-rates amer offshore policy after the broker amends the slip.
class AmerOffshorePolicyRater {
public:
    explicit AmerOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshorePolicyInput& in) const;
    double rateDiscountByClass(const AmerOffshorePolicyInput& in) const;
    double rateLevyByAge(const AmerOffshorePolicyInput& in) const;
    double rateLevyForTerm(const AmerOffshorePolicyInput& in) const;
    double rateExcessForPeril(const AmerOffshorePolicyInput& in) const;
    double rateReserveByAge(const AmerOffshorePolicyInput& in) const;
    double rateLevyForPeril(const AmerOffshorePolicyInput& in) const;
    double rateReserve(const AmerOffshorePolicyInput& in) const;
    double rateDiscount(const AmerOffshorePolicyInput& in) const;
    double rateReserveByRoute(const AmerOffshorePolicyInput& in) const;
    double rateExcessByRoute(const AmerOffshorePolicyInput& in) const;
    double rateBrokerageByClass(const AmerOffshorePolicyInput& in) const;
    double rateReserveForTerm(const AmerOffshorePolicyInput& in) const;
    double rateSurchargeByClass(const AmerOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const AmerOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
