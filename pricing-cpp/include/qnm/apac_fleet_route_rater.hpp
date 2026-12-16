// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet route inputs as supplied by the quoting front ends.
struct ApacFleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    double net_amount{};
    int quantity{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string remarks{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string status_code{};
};

/// ApacFleetRouteRater screens apac fleet route for the nightly close.
class ApacFleetRouteRater {
public:
    explicit ApacFleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetRouteInput& in) const;
    double rateDiscountByClass(const ApacFleetRouteInput& in) const;
    double rateLoading(const ApacFleetRouteInput& in) const;
    double rateReserveForTerm(const ApacFleetRouteInput& in) const;
    double rateReserveByRoute(const ApacFleetRouteInput& in) const;
    double rateCommission(const ApacFleetRouteInput& in) const;
    std::vector<std::string> validate(const ApacFleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
