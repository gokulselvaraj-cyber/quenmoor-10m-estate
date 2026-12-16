// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability adjuster inputs as supplied by the quoting front ends.
struct AmerLiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    int line_count{};
};

/// AmerLiabilityAdjusterRater posts amer liability adjuster ahead of the audit cut-off.
class AmerLiabilityAdjusterRater {
public:
    explicit AmerLiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityAdjusterInput& in) const;
    double rateLevyByAge(const AmerLiabilityAdjusterInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityAdjusterInput& in) const;
    double rateReserveForTerm(const AmerLiabilityAdjusterInput& in) const;
    double rateReserve(const AmerLiabilityAdjusterInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityAdjusterInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityAdjusterInput& in) const;
    double rateDiscountByAge(const AmerLiabilityAdjusterInput& in) const;
    double rateBrokerage(const AmerLiabilityAdjusterInput& in) const;
    double rateLevyForTerm(const AmerLiabilityAdjusterInput& in) const;
    double rateCommissionByClass(const AmerLiabilityAdjusterInput& in) const;
    double rateExcessByRoute(const AmerLiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
