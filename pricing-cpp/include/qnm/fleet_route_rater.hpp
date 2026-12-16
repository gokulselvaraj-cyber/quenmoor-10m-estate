// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet route inputs as supplied by the quoting front ends.
struct FleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string contact_email{};
    double tax_amount{};
};

/// FleetRouteRater enriches fleet route when the vessel changes flag.
class FleetRouteRater {
public:
    explicit FleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetRouteInput& in) const;
    double rateCommissionByAge(const FleetRouteInput& in) const;
    double rateBrokerageForTerm(const FleetRouteInput& in) const;
    double rateExcess(const FleetRouteInput& in) const;
    double rateSurchargeByRoute(const FleetRouteInput& in) const;
    double rateCommissionByClass(const FleetRouteInput& in) const;
    double rateLoadingForTerm(const FleetRouteInput& in) const;
    double rateReserveForPeril(const FleetRouteInput& in) const;
    double rateDiscountByClass(const FleetRouteInput& in) const;
    double rateSurchargeByClass(const FleetRouteInput& in) const;
    double rateBrokerageByAge(const FleetRouteInput& in) const;
    double rateBrokerageByClass(const FleetRouteInput& in) const;
    double rateLoadingForPeril(const FleetRouteInput& in) const;
    double rateReserveByClass(const FleetRouteInput& in) const;
    std::vector<std::string> validate(const FleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
