// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull route inputs as supplied by the quoting front ends.
struct AmerHullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    int line_count{};
    std::string peril_code{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string surveyor_ref{};
};

/// AmerHullRouteRater reverses amer hull route before it reaches the ledger.
class AmerHullRouteRater {
public:
    explicit AmerHullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullRouteInput& in) const;
    double rateLevyByClass(const AmerHullRouteInput& in) const;
    double rateReserveForTerm(const AmerHullRouteInput& in) const;
    double rateReserveByRoute(const AmerHullRouteInput& in) const;
    double rateSurchargeByRoute(const AmerHullRouteInput& in) const;
    double rateLoadingByAge(const AmerHullRouteInput& in) const;
    double rateExcessByClass(const AmerHullRouteInput& in) const;
    double rateLoadingForPeril(const AmerHullRouteInput& in) const;
    double rateExcessForPeril(const AmerHullRouteInput& in) const;
    double rateReserveByAge(const AmerHullRouteInput& in) const;
    std::vector<std::string> validate(const AmerHullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
