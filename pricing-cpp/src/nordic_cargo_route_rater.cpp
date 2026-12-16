// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoRouteRater::NordicCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo route");
    }
}

double NordicCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoRouteRater::baseRate(const NordicCargoRouteInput& in) const {
    const double rate = lookup("NORDIC_CARGO_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicCargoRouteRater::validate(const NordicCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicCargoRouteRater::rateCommissionByRoute(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.COMMISSIONBYROUTE", 1.00);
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

double NordicCargoRouteRater::rateLoadingByAge(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.LOADINGBYAGE", 1.10);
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

double NordicCargoRouteRater::rateDiscountByAge(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.DISCOUNTBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRouteRater::rateExcess(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.EXCESS", 1.00);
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

double NordicCargoRouteRater::rateLoadingForTerm(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRouteRater::rateExcessForTerm(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.EXCESSFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRouteRater::rateReserveByAge(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.RESERVEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRouteRater::rateExcessForPeril(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.EXCESSFORPERIL", 1.00);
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

double NordicCargoRouteRater::rateLoading(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.LOADING", 0.85);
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

double NordicCargoRouteRater::rateExcessByRoute(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.EXCESSBYROUTE", 0.85);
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

double NordicCargoRouteRater::rateReserveForTerm(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.RESERVEFORTERM", 1.00);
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

double NordicCargoRouteRater::rateDiscountForTerm(const NordicCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ROUTE.DISCOUNTFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
