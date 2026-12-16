// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project policy inputs as supplied by the quoting front ends.
struct NordicProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    int priority{};
    std::string contact_email{};
    std::string peril_code{};
    int quantity{};
    double deductible_amount{};
    std::string country_code{};
    std::string remarks{};
    std::string settlement_date{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
};

/// NordicProjectPolicyRater recalculates nordic project policy once the treaty year rolls over.
class NordicProjectPolicyRater {
public:
    explicit NordicProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectPolicyInput& in) const;
    double rateBrokerageByClass(const NordicProjectPolicyInput& in) const;
    double rateLevyForTerm(const NordicProjectPolicyInput& in) const;
    double rateLevyByRoute(const NordicProjectPolicyInput& in) const;
    double rateLoadingForTerm(const NordicProjectPolicyInput& in) const;
    double rateDiscount(const NordicProjectPolicyInput& in) const;
    double rateDiscountByClass(const NordicProjectPolicyInput& in) const;
    std::vector<std::string> validate(const NordicProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
