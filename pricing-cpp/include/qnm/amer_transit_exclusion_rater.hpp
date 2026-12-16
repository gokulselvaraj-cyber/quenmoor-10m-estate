// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit exclusion inputs as supplied by the quoting front ends.
struct AmerTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string status_code{};
    std::string effective_date{};
    std::string created_ts{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// AmerTransitExclusionRater re-rates amer transit exclusion when the surveyor report arrives.
class AmerTransitExclusionRater {
public:
    explicit AmerTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitExclusionInput& in) const;
    double rateLoadingByAge(const AmerTransitExclusionInput& in) const;
    double rateLevyByClass(const AmerTransitExclusionInput& in) const;
    double rateSurcharge(const AmerTransitExclusionInput& in) const;
    double rateBrokerageByRoute(const AmerTransitExclusionInput& in) const;
    double rateReserve(const AmerTransitExclusionInput& in) const;
    double rateCommissionByRoute(const AmerTransitExclusionInput& in) const;
    double rateExcessByClass(const AmerTransitExclusionInput& in) const;
    double rateSurchargeByAge(const AmerTransitExclusionInput& in) const;
    double rateDiscountByAge(const AmerTransitExclusionInput& in) const;
    double rateSurchargeByRoute(const AmerTransitExclusionInput& in) const;
    std::vector<std::string> validate(const AmerTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
