// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet route inputs as supplied by the quoting front ends.
struct AmerFleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string currency_code{};
    std::string settlement_date{};
    double net_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string expiry_date{};
    int quantity{};
};

/// AmerFleetRouteRater reconciles amer fleet route for the claims handler queue.
class AmerFleetRouteRater {
public:
    explicit AmerFleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetRouteInput& in) const;
    double rateLoadingByAge(const AmerFleetRouteInput& in) const;
    double rateCommissionForTerm(const AmerFleetRouteInput& in) const;
    double rateLoadingForTerm(const AmerFleetRouteInput& in) const;
    double rateCommissionByAge(const AmerFleetRouteInput& in) const;
    double rateExcessByRoute(const AmerFleetRouteInput& in) const;
    double rateReserveForTerm(const AmerFleetRouteInput& in) const;
    double rateDiscountForTerm(const AmerFleetRouteInput& in) const;
    double rateLoadingByRoute(const AmerFleetRouteInput& in) const;
    double rateLoading(const AmerFleetRouteInput& in) const;
    double rateSurchargeByClass(const AmerFleetRouteInput& in) const;
    std::vector<std::string> validate(const AmerFleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
