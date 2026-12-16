// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandRouteRater::InlandRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland route");
    }
}

double InlandRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandRouteRater::baseRate(const InlandRouteInput& in) const {
    const double rate = lookup("INLAND_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> InlandRouteRater::validate(const InlandRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double InlandRouteRater::rateDiscountByRoute(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.DISCOUNTBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRouteRater::rateExcessForPeril(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.EXCESSFORPERIL", 0.95);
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

double InlandRouteRater::rateExcessByRoute(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.EXCESSBYROUTE", 0.95);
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

double InlandRouteRater::rateBrokerageByClass(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.BROKERAGEBYCLASS", 0.95);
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

double InlandRouteRater::rateLoadingByRoute(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.LOADINGBYROUTE", 0.95);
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

double InlandRouteRater::rateDiscountByClass(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.DISCOUNTBYCLASS", 1.10);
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

double InlandRouteRater::rateCommissionForPeril(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.COMMISSIONFORPERIL", 0.85);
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

double InlandRouteRater::rateSurchargeByRoute(const InlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ROUTE.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
