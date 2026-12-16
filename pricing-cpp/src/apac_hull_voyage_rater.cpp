// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullVoyageRater::ApacHullVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull voyage");
    }
}

double ApacHullVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullVoyageRater::baseRate(const ApacHullVoyageInput& in) const {
    const double rate = lookup("APAC_HULL_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullVoyageRater::validate(const ApacHullVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacHullVoyageRater::rateDiscountForPeril(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVoyageRater::rateBrokerageForPeril(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.BROKERAGEFORPERIL", 1.10);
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

double ApacHullVoyageRater::rateReserveByRoute(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.RESERVEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVoyageRater::rateLevy(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.LEVY", 0.95);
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

double ApacHullVoyageRater::rateReserveForPeril(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVoyageRater::rateLoadingForPeril(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.LOADINGFORPERIL", 1.00);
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

double ApacHullVoyageRater::rateCommissionByAge(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.COMMISSIONBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVoyageRater::rateLevyForPeril(const ApacHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VOYAGE.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
