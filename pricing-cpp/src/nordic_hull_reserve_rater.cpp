// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullReserveRater::NordicHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull reserve");
    }
}

double NordicHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullReserveRater::baseRate(const NordicHullReserveInput& in) const {
    const double rate = lookup("NORDIC_HULL_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicHullReserveRater::validate(const NordicHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicHullReserveRater::rateExcess(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.EXCESS", 1.25);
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

double NordicHullReserveRater::rateExcessForTerm(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.EXCESSFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReserveRater::rateExcessByClass(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.EXCESSBYCLASS", 0.95);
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

double NordicHullReserveRater::rateLevy(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.LEVY", 1.00);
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

double NordicHullReserveRater::rateLoadingForPeril(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.LOADINGFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReserveRater::rateLevyForTerm(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReserveRater::rateSurchargeByAge(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.SURCHARGEBYAGE", 0.95);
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

double NordicHullReserveRater::rateLevyByClass(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.LEVYBYCLASS", 1.10);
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

double NordicHullReserveRater::rateDiscountByAge(const NordicHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RESERVE.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
