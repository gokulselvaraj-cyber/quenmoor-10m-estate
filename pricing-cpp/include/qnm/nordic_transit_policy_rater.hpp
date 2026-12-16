// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit policy inputs as supplied by the quoting front ends.
struct NordicTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    int container_count{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string port_of_loading{};
    double gross_amount{};
    double sum_insured{};
    std::string cargo_class{};
    double deductible_amount{};
    int line_count{};
};

/// NordicTransitPolicyRater loads nordic transit policy when the surveyor report arrives.
class NordicTransitPolicyRater {
public:
    explicit NordicTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitPolicyInput& in) const;
    double rateBrokerage(const NordicTransitPolicyInput& in) const;
    double rateReserve(const NordicTransitPolicyInput& in) const;
    double rateBrokerageByClass(const NordicTransitPolicyInput& in) const;
    double rateSurchargeByClass(const NordicTransitPolicyInput& in) const;
    double rateLevyByClass(const NordicTransitPolicyInput& in) const;
    double rateLevyForPeril(const NordicTransitPolicyInput& in) const;
    double rateExcessByClass(const NordicTransitPolicyInput& in) const;
    double rateDiscountByClass(const NordicTransitPolicyInput& in) const;
    double rateExcessByRoute(const NordicTransitPolicyInput& in) const;
    double rateBrokerageByRoute(const NordicTransitPolicyInput& in) const;
    std::vector<std::string> validate(const NordicTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
