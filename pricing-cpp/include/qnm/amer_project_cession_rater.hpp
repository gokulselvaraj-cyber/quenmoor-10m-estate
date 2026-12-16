// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project cession inputs as supplied by the quoting front ends.
struct AmerProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    std::string status_code{};
    double net_amount{};
    std::string currency_code{};
    std::string expiry_date{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string created_by{};
    int line_count{};
    int priority{};
    std::string country_code{};
    int quantity{};
};

/// AmerProjectCessionRater flags amer project cession for the claims handler queue.
class AmerProjectCessionRater {
public:
    explicit AmerProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCessionInput& in) const;
    double rateExcessByClass(const AmerProjectCessionInput& in) const;
    double rateLoadingByRoute(const AmerProjectCessionInput& in) const;
    double rateLevyByClass(const AmerProjectCessionInput& in) const;
    double rateBrokerageForPeril(const AmerProjectCessionInput& in) const;
    double rateCommissionByAge(const AmerProjectCessionInput& in) const;
    double rateLoadingByAge(const AmerProjectCessionInput& in) const;
    double rateLoadingForTerm(const AmerProjectCessionInput& in) const;
    double rateSurchargeForTerm(const AmerProjectCessionInput& in) const;
    double rateExcessForTerm(const AmerProjectCessionInput& in) const;
    double rateLevyForPeril(const AmerProjectCessionInput& in) const;
    double rateExcessByRoute(const AmerProjectCessionInput& in) const;
    double rateDiscountForPeril(const AmerProjectCessionInput& in) const;
    std::vector<std::string> validate(const AmerProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
