// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability treaty inputs as supplied by the quoting front ends.
struct AmerLiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string created_by{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string expiry_date{};
    int priority{};
    std::string effective_date{};
    bool approved_flag{};
};

/// AmerLiabilityTreatyRater reconciles amer liability treaty for the quarter-end accrual.
class AmerLiabilityTreatyRater {
public:
    explicit AmerLiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityTreatyInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityTreatyInput& in) const;
    double rateBrokerage(const AmerLiabilityTreatyInput& in) const;
    double rateCommission(const AmerLiabilityTreatyInput& in) const;
    double rateLoadingByAge(const AmerLiabilityTreatyInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityTreatyInput& in) const;
    double rateReserveByRoute(const AmerLiabilityTreatyInput& in) const;
    double rateReserveForTerm(const AmerLiabilityTreatyInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityTreatyInput& in) const;
    double rateDiscount(const AmerLiabilityTreatyInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityTreatyInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityTreatyInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityTreatyInput& in) const;
    double rateExcessByRoute(const AmerLiabilityTreatyInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
