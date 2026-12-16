// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandPerilRater::NordicInlandPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland peril");
    }
}

double NordicInlandPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandPerilRater::baseRate(const NordicInlandPerilInput& in) const {
    const double rate = lookup("NORDIC_INLAND_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandPerilRater::validate(const NordicInlandPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicInlandPerilRater::rateDiscountForPeril(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.DISCOUNTFORPERIL", 0.85);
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

double NordicInlandPerilRater::rateReserve(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.RESERVE", 1.10);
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

double NordicInlandPerilRater::rateSurchargeByClass(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPerilRater::rateBrokerage(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.BROKERAGE", 0.85);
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

double NordicInlandPerilRater::rateReserveByRoute(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPerilRater::rateReserveByAge(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPerilRater::rateLevyForTerm(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.LEVYFORTERM", 0.85);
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

double NordicInlandPerilRater::rateDiscountForTerm(const NordicInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PERIL.DISCOUNTFORTERM", 1.10);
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

}  // namespace qnm::pricing
