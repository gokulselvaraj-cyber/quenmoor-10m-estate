// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine route inputs as supplied by the quoting front ends.
struct IberiaMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    std::string effective_date{};
    std::string remarks{};
    std::string country_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
    int container_count{};
    int line_count{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string peril_code{};
};

/// IberiaMarineRouteRater allocates iberia marine route after the broker amends the slip.
class IberiaMarineRouteRater {
public:
    explicit IberiaMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineRouteInput& in) const;
    double rateLevyByAge(const IberiaMarineRouteInput& in) const;
    double rateDiscountByRoute(const IberiaMarineRouteInput& in) const;
    double rateBrokerageByAge(const IberiaMarineRouteInput& in) const;
    double rateBrokerage(const IberiaMarineRouteInput& in) const;
    double rateLevyForTerm(const IberiaMarineRouteInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineRouteInput& in) const;
    double rateCommissionByRoute(const IberiaMarineRouteInput& in) const;
    double rateDiscountForPeril(const IberiaMarineRouteInput& in) const;
    double rateLevyByClass(const IberiaMarineRouteInput& in) const;
    double rateSurcharge(const IberiaMarineRouteInput& in) const;
    double rateExcess(const IberiaMarineRouteInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineRouteInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineRouteInput& in) const;
    std::vector<std::string> validate(const IberiaMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
