// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit route inputs as supplied by the quoting front ends.
struct NordicTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    int priority{};
    std::string broker_ref{};
    double rate_pct{};
    double deductible_amount{};
};

/// NordicTransitRouteRater screens nordic transit route before it reaches the ledger.
class NordicTransitRouteRater {
public:
    explicit NordicTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitRouteInput& in) const;
    double rateLoadingByClass(const NordicTransitRouteInput& in) const;
    double rateReserve(const NordicTransitRouteInput& in) const;
    double rateLoading(const NordicTransitRouteInput& in) const;
    double rateDiscountForTerm(const NordicTransitRouteInput& in) const;
    double rateSurchargeForPeril(const NordicTransitRouteInput& in) const;
    double rateCommissionByRoute(const NordicTransitRouteInput& in) const;
    double rateLoadingByAge(const NordicTransitRouteInput& in) const;
    double rateReserveByClass(const NordicTransitRouteInput& in) const;
    double rateCommissionByClass(const NordicTransitRouteInput& in) const;
    std::vector<std::string> validate(const NordicTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
