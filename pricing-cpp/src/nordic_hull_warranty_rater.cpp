// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullWarrantyRater::NordicHullWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull warranty");
    }
}

double NordicHullWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullWarrantyRater::baseRate(const NordicHullWarrantyInput& in) const {
    const double rate = lookup("NORDIC_HULL_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullWarrantyRater::validate(const NordicHullWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicHullWarrantyRater::rateExcessByAge(const NordicHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_WARRANTY.EXCESSBYAGE", 0.95);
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

double NordicHullWarrantyRater::rateDiscountForPeril(const NordicHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_WARRANTY.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullWarrantyRater::rateExcessForPeril(const NordicHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_WARRANTY.EXCESSFORPERIL", 1.10);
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

double NordicHullWarrantyRater::rateDiscountByRoute(const NordicHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_WARRANTY.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullWarrantyRater::rateCommissionByAge(const NordicHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_WARRANTY.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
