// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore route inputs as supplied by the quoting front ends.
struct AmerOffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    std::string country_code{};
    int priority{};
    std::string broker_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string surveyor_ref{};
    int container_count{};
    std::string treaty_ref{};
    std::string status_code{};
    int quantity{};
};

/// AmerOffshoreRouteRater recalculates amer offshore route when the surveyor report arrives.
class AmerOffshoreRouteRater {
public:
    explicit AmerOffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreRouteInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreRouteInput& in) const;
    double rateLevyByAge(const AmerOffshoreRouteInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreRouteInput& in) const;
    double rateReserveForTerm(const AmerOffshoreRouteInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
