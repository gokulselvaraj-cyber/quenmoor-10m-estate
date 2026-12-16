// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectRouteRater::NordicProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project route");
    }
}

double NordicProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectRouteRater::baseRate(const NordicProjectRouteInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicProjectRouteRater::validate(const NordicProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicProjectRouteRater::rateReserveByClass(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.RESERVEBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateLoadingForTerm(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateExcessForTerm(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateDiscountForTerm(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.DISCOUNTFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateSurchargeByAge(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateSurchargeForTerm(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRouteRater::rateCommissionForPeril(const NordicProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ROUTE.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
