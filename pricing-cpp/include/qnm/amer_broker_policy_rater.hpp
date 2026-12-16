// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker policy inputs as supplied by the quoting front ends.
struct AmerBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    double reserve_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string peril_code{};
    std::string expiry_date{};
    int priority{};
    std::string surveyor_ref{};
    int container_count{};
    std::string effective_date{};
    std::string created_by{};
    std::string vessel_name{};
};

/// AmerBrokerPolicyRater re-rates amer broker policy for sanction screening.
class AmerBrokerPolicyRater {
public:
    explicit AmerBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerPolicyInput& in) const;
    double rateExcessByClass(const AmerBrokerPolicyInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerPolicyInput& in) const;
    double rateLoadingForTerm(const AmerBrokerPolicyInput& in) const;
    double rateDiscountByClass(const AmerBrokerPolicyInput& in) const;
    double rateExcessForPeril(const AmerBrokerPolicyInput& in) const;
    double rateReserveByRoute(const AmerBrokerPolicyInput& in) const;
    double rateReserveByAge(const AmerBrokerPolicyInput& in) const;
    double rateCommissionForTerm(const AmerBrokerPolicyInput& in) const;
    double rateExcessForTerm(const AmerBrokerPolicyInput& in) const;
    double rateCommissionByClass(const AmerBrokerPolicyInput& in) const;
    double rateExcess(const AmerBrokerPolicyInput& in) const;
    double rateSurchargeByAge(const AmerBrokerPolicyInput& in) const;
    double rateLevy(const AmerBrokerPolicyInput& in) const;
    double rateDiscountForPeril(const AmerBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const AmerBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
