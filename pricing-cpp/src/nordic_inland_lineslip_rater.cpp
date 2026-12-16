// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandLineslipRater::NordicInlandLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland lineslip");
    }
}

double NordicInlandLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandLineslipRater::baseRate(const NordicInlandLineslipInput& in) const {
    const double rate = lookup("NORDIC_INLAND_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicInlandLineslipRater::validate(const NordicInlandLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicInlandLineslipRater::rateBrokerageForPeril(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.BROKERAGEFORPERIL", 1.00);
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

double NordicInlandLineslipRater::rateDiscountForPeril(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.DISCOUNTFORPERIL", 1.00);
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

double NordicInlandLineslipRater::rateLevyByAge(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.LEVYBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLineslipRater::rateBrokerageForTerm(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.BROKERAGEFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLineslipRater::rateLevy(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.LEVY", 1.10);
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

double NordicInlandLineslipRater::rateDiscountByAge(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.DISCOUNTBYAGE", 0.95);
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

double NordicInlandLineslipRater::rateLevyForTerm(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.LEVYFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLineslipRater::rateLoadingByRoute(const NordicInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LINESLIP.LOADINGBYROUTE", 1.00);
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

}  // namespace qnm::pricing
