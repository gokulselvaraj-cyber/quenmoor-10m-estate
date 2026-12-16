// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull policy inputs as supplied by the quoting front ends.
struct HullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    double reserve_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string port_of_loading{};
    double sum_insured{};
    int line_count{};
    std::string broker_ref{};
};

/// HullPolicyRater recalculates hull policy when the surveyor report arrives.
class HullPolicyRater {
public:
    explicit HullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullPolicyInput& in) const;
    double rateReserve(const HullPolicyInput& in) const;
    double rateLevyForPeril(const HullPolicyInput& in) const;
    double rateLoadingForPeril(const HullPolicyInput& in) const;
    double rateExcessByClass(const HullPolicyInput& in) const;
    double rateCommissionByClass(const HullPolicyInput& in) const;
    std::vector<std::string> validate(const HullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
