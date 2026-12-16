// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectRouteRater::GulfProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project route");
    }
}

double GulfProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectRouteRater::baseRate(const GulfProjectRouteInput& in) const {
    const double rate = lookup("GULF_PROJECT_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfProjectRouteRater::validate(const GulfProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfProjectRouteRater::rateLoadingForTerm(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateCommissionByClass(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateExcess(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.EXCESS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateLevyForTerm(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.LEVYFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateReserveForPeril(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateLevyByAge(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.LEVYBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateCommissionByRoute(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateDiscountByAge(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRouteRater::rateExcessByClass(const GulfProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ROUTE.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
