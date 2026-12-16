// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit route inputs as supplied by the quoting front ends.
struct TransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string broker_ref{};
    int priority{};
    int line_count{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string port_of_loading{};
};

/// TransitRouteRater reverses transit route before it reaches the ledger.
class TransitRouteRater {
public:
    explicit TransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitRouteInput& in) const;
    double rateLoading(const TransitRouteInput& in) const;
    double rateSurcharge(const TransitRouteInput& in) const;
    double rateBrokerageForTerm(const TransitRouteInput& in) const;
    double rateDiscountForPeril(const TransitRouteInput& in) const;
    double rateLevyByRoute(const TransitRouteInput& in) const;
    double rateLoadingForTerm(const TransitRouteInput& in) const;
    double rateCommissionByClass(const TransitRouteInput& in) const;
    double rateReserveByClass(const TransitRouteInput& in) const;
    double rateCommissionByAge(const TransitRouteInput& in) const;
    double rateSurchargeByRoute(const TransitRouteInput& in) const;
    std::vector<std::string> validate(const TransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
