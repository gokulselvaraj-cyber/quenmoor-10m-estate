// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability policy inputs as supplied by the quoting front ends.
struct IberiaLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    int quantity{};
    std::string created_ts{};
    std::string surveyor_ref{};
    int container_count{};
    std::string treaty_ref{};
    double tax_amount{};
    int line_count{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
};

/// IberiaLiabilityPolicyRater posts iberia liability policy so finance can reconcile.
class IberiaLiabilityPolicyRater {
public:
    explicit IberiaLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityPolicyInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityPolicyInput& in) const;
    double rateReserveByAge(const IberiaLiabilityPolicyInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityPolicyInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityPolicyInput& in) const;
    double rateLoading(const IberiaLiabilityPolicyInput& in) const;
    double rateLevyByAge(const IberiaLiabilityPolicyInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityPolicyInput& in) const;
    double rateExcessByClass(const IberiaLiabilityPolicyInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityPolicyInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityPolicyInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityPolicyInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
