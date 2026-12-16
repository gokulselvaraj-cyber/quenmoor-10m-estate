// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability policy inputs as supplied by the quoting front ends.
struct NordicLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    int container_count{};
    std::string insured_name{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    int priority{};
    int quantity{};
    std::string contact_email{};
    std::string status_code{};
};

/// NordicLiabilityPolicyRater loads nordic liability policy for the monthly bordereau.
class NordicLiabilityPolicyRater {
public:
    explicit NordicLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityPolicyInput& in) const;
    double rateLoadingByClass(const NordicLiabilityPolicyInput& in) const;
    double rateExcessForPeril(const NordicLiabilityPolicyInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityPolicyInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityPolicyInput& in) const;
    double rateReserve(const NordicLiabilityPolicyInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityPolicyInput& in) const;
    double rateLevy(const NordicLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
