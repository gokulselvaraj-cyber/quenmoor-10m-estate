// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance claim inputs as supplied by the quoting front ends.
struct AmerReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string currency_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string country_code{};
    std::string effective_date{};
};

/// AmerReinsuranceClaimRater archives amer reinsurance claim after the broker amends the slip.
class AmerReinsuranceClaimRater {
public:
    explicit AmerReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceClaimInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceClaimInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceClaimInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceClaimInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceClaimInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceClaimInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceClaimInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
