// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland route inputs as supplied by the quoting front ends.
struct AmerInlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int line_count{};
    double reserve_amount{};
};

/// AmerInlandRouteRater approves amer inland route once the treaty year rolls over.
class AmerInlandRouteRater {
public:
    explicit AmerInlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandRouteInput& in) const;
    double rateDiscountForTerm(const AmerInlandRouteInput& in) const;
    double rateLevyByClass(const AmerInlandRouteInput& in) const;
    double rateReserveForTerm(const AmerInlandRouteInput& in) const;
    double rateSurchargeByRoute(const AmerInlandRouteInput& in) const;
    double rateDiscountByClass(const AmerInlandRouteInput& in) const;
    double rateLoadingByAge(const AmerInlandRouteInput& in) const;
    double rateExcessByRoute(const AmerInlandRouteInput& in) const;
    double rateLoading(const AmerInlandRouteInput& in) const;
    std::vector<std::string> validate(const AmerInlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
