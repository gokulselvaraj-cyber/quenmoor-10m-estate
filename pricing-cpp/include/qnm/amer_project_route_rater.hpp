// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project route inputs as supplied by the quoting front ends.
struct AmerProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    int container_count{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double rate_pct{};
    std::string cargo_class{};
    double sum_insured{};
};

/// AmerProjectRouteRater flags amer project route for the claims handler queue.
class AmerProjectRouteRater {
public:
    explicit AmerProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectRouteInput& in) const;
    double rateSurchargeForTerm(const AmerProjectRouteInput& in) const;
    double rateCommissionByRoute(const AmerProjectRouteInput& in) const;
    double rateExcessByClass(const AmerProjectRouteInput& in) const;
    double rateBrokerageByClass(const AmerProjectRouteInput& in) const;
    std::vector<std::string> validate(const AmerProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
