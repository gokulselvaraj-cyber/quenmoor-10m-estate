// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit adjuster inputs as supplied by the quoting front ends.
struct AmerTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    int container_count{};
    std::string expiry_date{};
    double reserve_amount{};
    double gross_amount{};
    int priority{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
};

/// AmerTransitAdjusterRater extracts amer transit adjuster ahead of the audit cut-off.
class AmerTransitAdjusterRater {
public:
    explicit AmerTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitAdjusterInput& in) const;
    double rateDiscountByClass(const AmerTransitAdjusterInput& in) const;
    double rateExcess(const AmerTransitAdjusterInput& in) const;
    double rateCommissionForPeril(const AmerTransitAdjusterInput& in) const;
    double rateReserveForTerm(const AmerTransitAdjusterInput& in) const;
    double rateReserveByClass(const AmerTransitAdjusterInput& in) const;
    double rateLevyByAge(const AmerTransitAdjusterInput& in) const;
    double rateLoadingByRoute(const AmerTransitAdjusterInput& in) const;
    double rateDiscount(const AmerTransitAdjusterInput& in) const;
    double rateSurcharge(const AmerTransitAdjusterInput& in) const;
    double rateReserveForPeril(const AmerTransitAdjusterInput& in) const;
    double rateDiscountByRoute(const AmerTransitAdjusterInput& in) const;
    double rateSurchargeForTerm(const AmerTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
