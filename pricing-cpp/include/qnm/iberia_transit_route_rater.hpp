// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit route inputs as supplied by the quoting front ends.
struct IberiaTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string effective_date{};
    std::string treaty_ref{};
    int line_count{};
    std::string surveyor_ref{};
    std::string updated_ts{};
};

/// IberiaTransitRouteRater extracts iberia transit route after the broker amends the slip.
class IberiaTransitRouteRater {
public:
    explicit IberiaTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitRouteInput& in) const;
    double rateReserveForTerm(const IberiaTransitRouteInput& in) const;
    double rateCommissionByClass(const IberiaTransitRouteInput& in) const;
    double rateSurcharge(const IberiaTransitRouteInput& in) const;
    double rateLoadingByClass(const IberiaTransitRouteInput& in) const;
    double rateExcessForTerm(const IberiaTransitRouteInput& in) const;
    double rateExcessForPeril(const IberiaTransitRouteInput& in) const;
    double rateCommissionForTerm(const IberiaTransitRouteInput& in) const;
    double rateLevyByRoute(const IberiaTransitRouteInput& in) const;
    double rateReserve(const IberiaTransitRouteInput& in) const;
    double rateLevyForPeril(const IberiaTransitRouteInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitRouteInput& in) const;
    std::vector<std::string> validate(const IberiaTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
