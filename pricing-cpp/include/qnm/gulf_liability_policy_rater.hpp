// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability policy inputs as supplied by the quoting front ends.
struct GulfLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string treaty_ref{};
    int quantity{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string created_ts{};
    double gross_amount{};
    bool lien_flag{};
};

/// GulfLiabilityPolicyRater reverses gulf liability policy for the claims handler queue.
class GulfLiabilityPolicyRater {
public:
    explicit GulfLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityPolicyInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityPolicyInput& in) const;
    double rateReserveForPeril(const GulfLiabilityPolicyInput& in) const;
    double rateExcess(const GulfLiabilityPolicyInput& in) const;
    double rateCommissionByRoute(const GulfLiabilityPolicyInput& in) const;
    double rateExcessForPeril(const GulfLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
