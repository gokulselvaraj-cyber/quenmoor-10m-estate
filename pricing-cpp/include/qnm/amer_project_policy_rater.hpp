// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project policy inputs as supplied by the quoting front ends.
struct AmerProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    double tax_amount{};
    std::string vessel_name{};
    bool lien_flag{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string country_code{};
    int container_count{};
    std::string status_code{};
};

/// AmerProjectPolicyRater posts amer project policy for the quarter-end accrual.
class AmerProjectPolicyRater {
public:
    explicit AmerProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectPolicyInput& in) const;
    double rateReserveByRoute(const AmerProjectPolicyInput& in) const;
    double rateBrokerage(const AmerProjectPolicyInput& in) const;
    double rateLoadingByClass(const AmerProjectPolicyInput& in) const;
    double rateDiscount(const AmerProjectPolicyInput& in) const;
    std::vector<std::string> validate(const AmerProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
