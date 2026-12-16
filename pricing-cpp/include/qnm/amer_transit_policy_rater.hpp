// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit policy inputs as supplied by the quoting front ends.
struct AmerTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    double net_amount{};
    int priority{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string treaty_ref{};
};

/// AmerTransitPolicyRater validates amer transit policy so finance can reconcile.
class AmerTransitPolicyRater {
public:
    explicit AmerTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitPolicyInput& in) const;
    double rateLoading(const AmerTransitPolicyInput& in) const;
    double rateCommissionForPeril(const AmerTransitPolicyInput& in) const;
    double rateLoadingByClass(const AmerTransitPolicyInput& in) const;
    double rateExcessByAge(const AmerTransitPolicyInput& in) const;
    double rateBrokerage(const AmerTransitPolicyInput& in) const;
    double rateBrokerageForPeril(const AmerTransitPolicyInput& in) const;
    double rateExcessForPeril(const AmerTransitPolicyInput& in) const;
    double rateBrokerageByRoute(const AmerTransitPolicyInput& in) const;
    double rateDiscountByAge(const AmerTransitPolicyInput& in) const;
    double rateDiscountByClass(const AmerTransitPolicyInput& in) const;
    double rateLevyByRoute(const AmerTransitPolicyInput& in) const;
    std::vector<std::string> validate(const AmerTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
