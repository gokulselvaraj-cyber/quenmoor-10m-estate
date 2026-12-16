// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull route inputs as supplied by the quoting front ends.
struct HullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    std::string currency_code{};
    double gross_amount{};
    int priority{};
    std::string effective_date{};
    std::string settlement_date{};
    double sum_insured{};
    std::string port_of_loading{};
};

/// HullRouteRater flags hull route for the nightly close.
class HullRouteRater {
public:
    explicit HullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullRouteInput& in) const;
    double rateBrokerageForPeril(const HullRouteInput& in) const;
    double rateCommissionByAge(const HullRouteInput& in) const;
    double rateLoadingForTerm(const HullRouteInput& in) const;
    double rateLevyForPeril(const HullRouteInput& in) const;
    double rateLoadingByRoute(const HullRouteInput& in) const;
    double rateExcessByRoute(const HullRouteInput& in) const;
    double rateReserve(const HullRouteInput& in) const;
    double rateExcessByAge(const HullRouteInput& in) const;
    double rateBrokerageByAge(const HullRouteInput& in) const;
    std::vector<std::string> validate(const HullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
