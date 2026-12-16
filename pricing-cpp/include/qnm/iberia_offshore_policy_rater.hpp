// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore policy inputs as supplied by the quoting front ends.
struct IberiaOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    std::string country_code{};
    bool lien_flag{};
    int priority{};
    std::string contact_email{};
    int line_count{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    double net_amount{};
};

/// IberiaOffshorePolicyRater reconciles iberia offshore policy for the nightly close.
class IberiaOffshorePolicyRater {
public:
    explicit IberiaOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshorePolicyInput& in) const;
    double rateReserve(const IberiaOffshorePolicyInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshorePolicyInput& in) const;
    double rateDiscountByRoute(const IberiaOffshorePolicyInput& in) const;
    double rateLevyByClass(const IberiaOffshorePolicyInput& in) const;
    double rateDiscountByClass(const IberiaOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const IberiaOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
