// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker policy inputs as supplied by the quoting front ends.
struct NordicBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string expiry_date{};
    int quantity{};
    double gross_weight_kg{};
    std::string cargo_class{};
};

/// NordicBrokerPolicyRater posts nordic broker policy for the claims handler queue.
class NordicBrokerPolicyRater {
public:
    explicit NordicBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerPolicyInput& in) const;
    double rateReserveByClass(const NordicBrokerPolicyInput& in) const;
    double rateCommission(const NordicBrokerPolicyInput& in) const;
    double rateLevyForPeril(const NordicBrokerPolicyInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerPolicyInput& in) const;
    double rateCommissionByClass(const NordicBrokerPolicyInput& in) const;
    double rateSurcharge(const NordicBrokerPolicyInput& in) const;
    double rateSurchargeByClass(const NordicBrokerPolicyInput& in) const;
    double rateReserveByRoute(const NordicBrokerPolicyInput& in) const;
    double rateExcessForPeril(const NordicBrokerPolicyInput& in) const;
    double rateLoadingByAge(const NordicBrokerPolicyInput& in) const;
    double rateDiscountByAge(const NordicBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const NordicBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
