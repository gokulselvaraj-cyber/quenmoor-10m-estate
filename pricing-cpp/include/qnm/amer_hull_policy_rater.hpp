// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull policy inputs as supplied by the quoting front ends.
struct AmerHullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    int priority{};
    std::string created_by{};
    std::string cargo_class{};
    std::string port_of_loading{};
    double net_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string peril_code{};
    std::string updated_ts{};
    int container_count{};
    std::string broker_ref{};
};

/// AmerHullPolicyRater screens amer hull policy when the surveyor report arrives.
class AmerHullPolicyRater {
public:
    explicit AmerHullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullPolicyInput& in) const;
    double rateBrokerageByRoute(const AmerHullPolicyInput& in) const;
    double rateBrokerageForTerm(const AmerHullPolicyInput& in) const;
    double rateLoadingForPeril(const AmerHullPolicyInput& in) const;
    double rateDiscount(const AmerHullPolicyInput& in) const;
    double rateBrokerageByAge(const AmerHullPolicyInput& in) const;
    double rateLevyByClass(const AmerHullPolicyInput& in) const;
    double rateCommissionByAge(const AmerHullPolicyInput& in) const;
    double rateBrokerage(const AmerHullPolicyInput& in) const;
    double rateDiscountByClass(const AmerHullPolicyInput& in) const;
    double rateDiscountForTerm(const AmerHullPolicyInput& in) const;
    double rateLevyForPeril(const AmerHullPolicyInput& in) const;
    double rateLevy(const AmerHullPolicyInput& in) const;
    double rateCommissionByClass(const AmerHullPolicyInput& in) const;
    std::vector<std::string> validate(const AmerHullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
