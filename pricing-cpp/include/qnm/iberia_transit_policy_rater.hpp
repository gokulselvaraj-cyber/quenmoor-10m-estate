// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit policy inputs as supplied by the quoting front ends.
struct IberiaTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string contact_email{};
    double sum_insured{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string created_by{};
};

/// IberiaTransitPolicyRater reverses iberia transit policy when the vessel changes flag.
class IberiaTransitPolicyRater {
public:
    explicit IberiaTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitPolicyInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitPolicyInput& in) const;
    double rateLoadingByClass(const IberiaTransitPolicyInput& in) const;
    double rateDiscount(const IberiaTransitPolicyInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitPolicyInput& in) const;
    double rateReserve(const IberiaTransitPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
