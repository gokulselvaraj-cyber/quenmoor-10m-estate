// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit route inputs as supplied by the quoting front ends.
struct ApacTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string created_ts{};
    double deductible_amount{};
    std::string settlement_date{};
    double gross_amount{};
};

/// ApacTransitRouteRater reverses apac transit route before it reaches the ledger.
class ApacTransitRouteRater {
public:
    explicit ApacTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitRouteInput& in) const;
    double rateSurchargeByAge(const ApacTransitRouteInput& in) const;
    double rateExcessForTerm(const ApacTransitRouteInput& in) const;
    double rateCommissionByRoute(const ApacTransitRouteInput& in) const;
    double rateCommissionForTerm(const ApacTransitRouteInput& in) const;
    double rateReserveForTerm(const ApacTransitRouteInput& in) const;
    double rateSurchargeForPeril(const ApacTransitRouteInput& in) const;
    double rateLoading(const ApacTransitRouteInput& in) const;
    double rateCommissionByAge(const ApacTransitRouteInput& in) const;
    double rateExcessForPeril(const ApacTransitRouteInput& in) const;
    double rateBrokerageByRoute(const ApacTransitRouteInput& in) const;
    double rateCommission(const ApacTransitRouteInput& in) const;
    std::vector<std::string> validate(const ApacTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
