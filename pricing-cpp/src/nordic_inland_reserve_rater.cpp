// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandReserveRater::NordicInlandReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland reserve");
    }
}

double NordicInlandReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandReserveRater::baseRate(const NordicInlandReserveInput& in) const {
    const double rate = lookup("NORDIC_INLAND_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicInlandReserveRater::validate(const NordicInlandReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicInlandReserveRater::rateReserveByAge(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.RESERVEBYAGE", 1.25);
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

double NordicInlandReserveRater::rateLevyByRoute(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.LEVYBYROUTE", 1.00);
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

double NordicInlandReserveRater::rateLevyForPeril(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.LEVYFORPERIL", 1.00);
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

double NordicInlandReserveRater::rateDiscountByClass(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReserveRater::rateLoading(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.LOADING", 0.85);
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

double NordicInlandReserveRater::rateCommissionByRoute(const NordicInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RESERVE.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
