// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageRouteRater::GulfStorageRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage route");
    }
}

double GulfStorageRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageRouteRater::baseRate(const GulfStorageRouteInput& in) const {
    const double rate = lookup("GULF_STORAGE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfStorageRouteRater::validate(const GulfStorageRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfStorageRouteRater::rateSurchargeByRoute(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateLoadingForPeril(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.LOADINGFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateLoadingByRoute(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.LOADINGBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateBrokerageForTerm(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateBrokerage(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.BROKERAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateExcessForTerm(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateReserveByClass(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.RESERVEBYCLASS", 1.10);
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

double GulfStorageRouteRater::rateReserveForTerm(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.RESERVEFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRouteRater::rateDiscountByAge(const GulfStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ROUTE.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 1000) {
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
