// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoRouteRater::EmeaCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo route");
    }
}

double EmeaCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoRouteRater::baseRate(const EmeaCargoRouteInput& in) const {
    const double rate = lookup("EMEA_CARGO_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoRouteRater::validate(const EmeaCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaCargoRouteRater::rateLevyByAge(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.LEVYBYAGE", 0.85);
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

double EmeaCargoRouteRater::rateLevy(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.LEVY", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateReserveByAge(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.RESERVEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateExcessForPeril(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.EXCESSFORPERIL", 1.25);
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

double EmeaCargoRouteRater::rateBrokerage(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.BROKERAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateDiscount(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.DISCOUNT", 0.85);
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

double EmeaCargoRouteRater::rateSurchargeByClass(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateDiscountByRoute(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateSurcharge(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.SURCHARGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateLevyByRoute(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.LEVYBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateLoadingByClass(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.LOADINGBYCLASS", 1.25);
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

double EmeaCargoRouteRater::rateReserveForTerm(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.RESERVEFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRouteRater::rateDiscountByClass(const EmeaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ROUTE.DISCOUNTBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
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
