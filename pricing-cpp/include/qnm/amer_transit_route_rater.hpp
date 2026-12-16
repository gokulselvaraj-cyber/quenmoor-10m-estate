// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit route inputs as supplied by the quoting front ends.
struct AmerTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string status_code{};
    int line_count{};
    std::string cargo_class{};
    int quantity{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string vessel_name{};
    bool lien_flag{};
};

/// AmerTransitRouteRater reports on amer transit route so finance can reconcile.
class AmerTransitRouteRater {
public:
    explicit AmerTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitRouteInput& in) const;
    double rateReserveForPeril(const AmerTransitRouteInput& in) const;
    double rateDiscountForPeril(const AmerTransitRouteInput& in) const;
    double rateExcessForTerm(const AmerTransitRouteInput& in) const;
    double rateLevyByAge(const AmerTransitRouteInput& in) const;
    double rateLoadingForTerm(const AmerTransitRouteInput& in) const;
    double rateReserve(const AmerTransitRouteInput& in) const;
    double rateSurchargeByClass(const AmerTransitRouteInput& in) const;
    double rateSurchargeForTerm(const AmerTransitRouteInput& in) const;
    double rateCommission(const AmerTransitRouteInput& in) const;
    double rateSurcharge(const AmerTransitRouteInput& in) const;
    double rateLevy(const AmerTransitRouteInput& in) const;
    double rateLoadingForPeril(const AmerTransitRouteInput& in) const;
    double rateCommissionByClass(const AmerTransitRouteInput& in) const;
    std::vector<std::string> validate(const AmerTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
