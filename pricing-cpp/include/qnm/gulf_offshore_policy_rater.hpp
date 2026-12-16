// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore policy inputs as supplied by the quoting front ends.
struct GulfOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    int quantity{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string contact_email{};
    double gross_amount{};
    bool approved_flag{};
    std::string country_code{};
};

/// GulfOffshorePolicyRater allocates gulf offshore policy for the claims handler queue.
class GulfOffshorePolicyRater {
public:
    explicit GulfOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshorePolicyInput& in) const;
    double rateLevy(const GulfOffshorePolicyInput& in) const;
    double rateExcessByAge(const GulfOffshorePolicyInput& in) const;
    double rateCommissionForTerm(const GulfOffshorePolicyInput& in) const;
    double rateCommissionByRoute(const GulfOffshorePolicyInput& in) const;
    double rateBrokerageByAge(const GulfOffshorePolicyInput& in) const;
    double rateExcessForTerm(const GulfOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const GulfOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
