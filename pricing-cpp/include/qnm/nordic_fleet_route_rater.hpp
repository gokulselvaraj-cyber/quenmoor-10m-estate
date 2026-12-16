// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet route inputs as supplied by the quoting front ends.
struct NordicFleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string currency_code{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string effective_date{};
    double rate_pct{};
};

/// NordicFleetRouteRater reverses nordic fleet route for the monthly bordereau.
class NordicFleetRouteRater {
public:
    explicit NordicFleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetRouteInput& in) const;
    double rateExcessByRoute(const NordicFleetRouteInput& in) const;
    double rateReserveByAge(const NordicFleetRouteInput& in) const;
    double rateDiscountByRoute(const NordicFleetRouteInput& in) const;
    double rateSurcharge(const NordicFleetRouteInput& in) const;
    double rateBrokerageByRoute(const NordicFleetRouteInput& in) const;
    double rateReserve(const NordicFleetRouteInput& in) const;
    double rateDiscountByClass(const NordicFleetRouteInput& in) const;
    std::vector<std::string> validate(const NordicFleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
