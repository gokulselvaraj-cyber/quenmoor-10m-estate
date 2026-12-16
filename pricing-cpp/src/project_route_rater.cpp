// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectRouteRater::ProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project route");
    }
}

double ProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectRouteRater::baseRate(const ProjectRouteInput& in) const {
    const double rate = lookup("PROJECT_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ProjectRouteRater::validate(const ProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ProjectRouteRater::rateCommissionByAge(const ProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ROUTE.COMMISSIONBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRouteRater::rateSurchargeForTerm(const ProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ROUTE.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRouteRater::rateCommissionForTerm(const ProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ROUTE.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRouteRater::rateLevyForTerm(const ProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ROUTE.LEVYFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
