// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullReserveRater::GulfHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull reserve");
    }
}

double GulfHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullReserveRater::baseRate(const GulfHullReserveInput& in) const {
    const double rate = lookup("GULF_HULL_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfHullReserveRater::validate(const GulfHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfHullReserveRater::rateSurchargeByRoute(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.SURCHARGEBYROUTE", 0.95);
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

double GulfHullReserveRater::rateDiscountByClass(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateLoadingByAge(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.LOADINGBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateReserveByClass(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.RESERVEBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateCommissionByClass(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.COMMISSIONBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateSurchargeByClass(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.SURCHARGEBYCLASS", 1.00);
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

double GulfHullReserveRater::rateBrokerageByRoute(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.BROKERAGEBYROUTE", 0.95);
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

double GulfHullReserveRater::rateLoading(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.LOADING", 1.10);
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

double GulfHullReserveRater::rateReserveForTerm(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.RESERVEFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateCommissionForPeril(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullReserveRater::rateLevyForPeril(const GulfHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RESERVE.LEVYFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
