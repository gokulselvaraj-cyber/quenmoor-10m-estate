// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project claim inputs as supplied by the quoting front ends.
struct AmerProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    double net_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string country_code{};
    double rate_pct{};
    std::string currency_code{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    int priority{};
};

/// AmerProjectClaimRater flags amer project claim for sanction screening.
class AmerProjectClaimRater {
public:
    explicit AmerProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectClaimInput& in) const;
    double rateExcessByRoute(const AmerProjectClaimInput& in) const;
    double rateSurcharge(const AmerProjectClaimInput& in) const;
    double rateSurchargeForPeril(const AmerProjectClaimInput& in) const;
    double rateLoadingByAge(const AmerProjectClaimInput& in) const;
    double rateLevyByRoute(const AmerProjectClaimInput& in) const;
    double rateExcessForPeril(const AmerProjectClaimInput& in) const;
    double rateDiscountByClass(const AmerProjectClaimInput& in) const;
    double rateExcessByClass(const AmerProjectClaimInput& in) const;
    double rateCommission(const AmerProjectClaimInput& in) const;
    std::vector<std::string> validate(const AmerProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
