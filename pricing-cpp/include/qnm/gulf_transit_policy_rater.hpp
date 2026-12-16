// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit policy inputs as supplied by the quoting front ends.
struct GulfTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string cargo_class{};
    std::string created_ts{};
    double sum_insured{};
    std::string port_of_discharge{};
    double tax_amount{};
    double net_amount{};
    std::string contact_email{};
};

/// GulfTransitPolicyRater extracts gulf transit policy for the claims handler queue.
class GulfTransitPolicyRater {
public:
    explicit GulfTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitPolicyInput& in) const;
    double rateReserveForTerm(const GulfTransitPolicyInput& in) const;
    double rateSurchargeForPeril(const GulfTransitPolicyInput& in) const;
    double rateBrokerageByRoute(const GulfTransitPolicyInput& in) const;
    double rateBrokerageForTerm(const GulfTransitPolicyInput& in) const;
    double rateSurchargeByAge(const GulfTransitPolicyInput& in) const;
    double rateBrokerage(const GulfTransitPolicyInput& in) const;
    double rateDiscountByAge(const GulfTransitPolicyInput& in) const;
    double rateSurchargeByRoute(const GulfTransitPolicyInput& in) const;
    double rateLevyByClass(const GulfTransitPolicyInput& in) const;
    double rateReserveByAge(const GulfTransitPolicyInput& in) const;
    double rateSurchargeByClass(const GulfTransitPolicyInput& in) const;
    double rateLevy(const GulfTransitPolicyInput& in) const;
    double rateDiscountByClass(const GulfTransitPolicyInput& in) const;
    double rateBrokerageForPeril(const GulfTransitPolicyInput& in) const;
    std::vector<std::string> validate(const GulfTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
