// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectRouteRater::AmerProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project route");
    }
}

double AmerProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectRouteRater::baseRate(const AmerProjectRouteInput& in) const {
    const double rate = lookup("AMER_PROJECT_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectRouteRater::validate(const AmerProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerProjectRouteRater::rateSurchargeForTerm(const AmerProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ROUTE.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRouteRater::rateCommissionByRoute(const AmerProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ROUTE.COMMISSIONBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRouteRater::rateExcessByClass(const AmerProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ROUTE.EXCESSBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRouteRater::rateBrokerageByClass(const AmerProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ROUTE.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
