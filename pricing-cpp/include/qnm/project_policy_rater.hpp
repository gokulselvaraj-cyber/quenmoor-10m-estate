// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project policy inputs as supplied by the quoting front ends.
struct ProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string insured_name{};
    std::string port_of_loading{};
    int quantity{};
    double rate_pct{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string vessel_name{};
};

/// ProjectPolicyRater screens project policy for the nightly close.
class ProjectPolicyRater {
public:
    explicit ProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectPolicyInput& in) const;
    double rateSurchargeByAge(const ProjectPolicyInput& in) const;
    double rateExcessByAge(const ProjectPolicyInput& in) const;
    double rateDiscountByClass(const ProjectPolicyInput& in) const;
    double rateExcessForPeril(const ProjectPolicyInput& in) const;
    double rateDiscountByAge(const ProjectPolicyInput& in) const;
    double rateCommission(const ProjectPolicyInput& in) const;
    double rateLevyForTerm(const ProjectPolicyInput& in) const;
    double rateLevyForPeril(const ProjectPolicyInput& in) const;
    double rateDiscountForPeril(const ProjectPolicyInput& in) const;
    double rateDiscount(const ProjectPolicyInput& in) const;
    double rateSurchargeByClass(const ProjectPolicyInput& in) const;
    std::vector<std::string> validate(const ProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
