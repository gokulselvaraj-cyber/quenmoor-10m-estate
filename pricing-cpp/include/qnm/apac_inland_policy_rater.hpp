// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland policy inputs as supplied by the quoting front ends.
struct ApacInlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    int container_count{};
    std::string vessel_name{};
    int quantity{};
    double tax_amount{};
    std::string status_code{};
    std::string contact_email{};
    int line_count{};
    std::string peril_code{};
    double deductible_amount{};
    std::string created_ts{};
    std::string insured_name{};
};

/// ApacInlandPolicyRater allocates apac inland policy for the nightly close.
class ApacInlandPolicyRater {
public:
    explicit ApacInlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandPolicyInput& in) const;
    double rateBrokerageByRoute(const ApacInlandPolicyInput& in) const;
    double rateDiscount(const ApacInlandPolicyInput& in) const;
    double rateDiscountForPeril(const ApacInlandPolicyInput& in) const;
    double rateExcessByClass(const ApacInlandPolicyInput& in) const;
    double rateLevy(const ApacInlandPolicyInput& in) const;
    double rateSurchargeByAge(const ApacInlandPolicyInput& in) const;
    double rateSurchargeForPeril(const ApacInlandPolicyInput& in) const;
    double rateLoadingForTerm(const ApacInlandPolicyInput& in) const;
    double rateLevyByAge(const ApacInlandPolicyInput& in) const;
    double rateDiscountForTerm(const ApacInlandPolicyInput& in) const;
    double rateLevyForTerm(const ApacInlandPolicyInput& in) const;
    double rateBrokerage(const ApacInlandPolicyInput& in) const;
    double rateExcessByAge(const ApacInlandPolicyInput& in) const;
    std::vector<std::string> validate(const ApacInlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
