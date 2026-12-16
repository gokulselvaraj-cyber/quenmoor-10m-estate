// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectLineslipRater::ProjectLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project lineslip");
    }
}

double ProjectLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectLineslipRater::baseRate(const ProjectLineslipInput& in) const {
    const double rate = lookup("PROJECT_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ProjectLineslipRater::validate(const ProjectLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ProjectLineslipRater::rateLevy(const ProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LINESLIP.LEVY", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLineslipRater::rateExcessForPeril(const ProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LINESLIP.EXCESSFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLineslipRater::rateSurchargeByRoute(const ProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LINESLIP.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLineslipRater::rateSurchargeForPeril(const ProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LINESLIP.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLineslipRater::rateDiscountForTerm(const ProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LINESLIP.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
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
