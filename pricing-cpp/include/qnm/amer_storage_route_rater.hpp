// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage route inputs as supplied by the quoting front ends.
struct AmerStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    double gross_amount{};
    std::string country_code{};
    std::string settlement_date{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string broker_ref{};
    int line_count{};
};

/// AmerStorageRouteRater extracts amer storage route so finance can reconcile.
class AmerStorageRouteRater {
public:
    explicit AmerStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageRouteInput& in) const;
    double rateCommissionByAge(const AmerStorageRouteInput& in) const;
    double rateLevy(const AmerStorageRouteInput& in) const;
    double rateLoadingForTerm(const AmerStorageRouteInput& in) const;
    double rateReserveForTerm(const AmerStorageRouteInput& in) const;
    double rateCommissionByClass(const AmerStorageRouteInput& in) const;
    double rateSurchargeByAge(const AmerStorageRouteInput& in) const;
    double rateCommissionForPeril(const AmerStorageRouteInput& in) const;
    double rateLoadingForPeril(const AmerStorageRouteInput& in) const;
    double rateLevyByAge(const AmerStorageRouteInput& in) const;
    double rateSurchargeByRoute(const AmerStorageRouteInput& in) const;
    double rateExcessForTerm(const AmerStorageRouteInput& in) const;
    double rateLevyByRoute(const AmerStorageRouteInput& in) const;
    double rateLoadingByAge(const AmerStorageRouteInput& in) const;
    double rateDiscountByAge(const AmerStorageRouteInput& in) const;
    std::vector<std::string> validate(const AmerStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
