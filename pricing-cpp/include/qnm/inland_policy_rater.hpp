// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland policy inputs as supplied by the quoting front ends.
struct InlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
    int quantity{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// InlandPolicyRater re-rates inland policy ahead of the audit cut-off.
class InlandPolicyRater {
public:
    explicit InlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandPolicyInput& in) const;
    double rateBrokerageByAge(const InlandPolicyInput& in) const;
    double rateLevy(const InlandPolicyInput& in) const;
    double rateSurchargeByRoute(const InlandPolicyInput& in) const;
    double rateLevyForTerm(const InlandPolicyInput& in) const;
    double rateLoadingByClass(const InlandPolicyInput& in) const;
    double rateDiscountByAge(const InlandPolicyInput& in) const;
    double rateSurchargeForPeril(const InlandPolicyInput& in) const;
    double rateLevyByClass(const InlandPolicyInput& in) const;
    double rateLoadingByAge(const InlandPolicyInput& in) const;
    std::vector<std::string> validate(const InlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
