// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoReserveRater::NordicCargoReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo reserve");
    }
}

double NordicCargoReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoReserveRater::baseRate(const NordicCargoReserveInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicCargoReserveRater::validate(const NordicCargoReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicCargoReserveRater::rateCommission(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.COMMISSION", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReserveRater::rateSurchargeForTerm(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReserveRater::rateBrokerageForTerm(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.BROKERAGEFORTERM", 0.95);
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

double NordicCargoReserveRater::rateLevyByRoute(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.LEVYBYROUTE", 1.25);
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

double NordicCargoReserveRater::rateBrokerageByRoute(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.BROKERAGEBYROUTE", 0.85);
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

double NordicCargoReserveRater::rateDiscountByClass(const NordicCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RESERVE.DISCOUNTBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
