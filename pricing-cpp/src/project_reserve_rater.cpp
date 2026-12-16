// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectReserveRater::ProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project reserve");
    }
}

double ProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectReserveRater::baseRate(const ProjectReserveInput& in) const {
    const double rate = lookup("PROJECT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ProjectReserveRater::validate(const ProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ProjectReserveRater::rateReserveByRoute(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.RESERVEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateExcessForTerm(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.EXCESSFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateCommissionForPeril(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateBrokerageByRoute(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateBrokerageByClass(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateCommissionByClass(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateDiscountByAge(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateCommissionByAge(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReserveRater::rateLoadingByClass(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.LOADINGBYCLASS", 1.00);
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

double ProjectReserveRater::rateBrokerageForTerm(const ProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RESERVE.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
