// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland policy inputs as supplied by the quoting front ends.
struct NordicInlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    double rate_pct{};
    int priority{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string port_of_loading{};
    double gross_amount{};
};

/// NordicInlandPolicyRater allocates nordic inland policy so finance can reconcile.
class NordicInlandPolicyRater {
public:
    explicit NordicInlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandPolicyInput& in) const;
    double rateBrokerageForTerm(const NordicInlandPolicyInput& in) const;
    double rateLoadingForPeril(const NordicInlandPolicyInput& in) const;
    double rateSurchargeByClass(const NordicInlandPolicyInput& in) const;
    double rateBrokerageForPeril(const NordicInlandPolicyInput& in) const;
    double rateCommissionByRoute(const NordicInlandPolicyInput& in) const;
    double rateDiscountByAge(const NordicInlandPolicyInput& in) const;
    double rateCommissionByAge(const NordicInlandPolicyInput& in) const;
    double rateDiscountForTerm(const NordicInlandPolicyInput& in) const;
    std::vector<std::string> validate(const NordicInlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
