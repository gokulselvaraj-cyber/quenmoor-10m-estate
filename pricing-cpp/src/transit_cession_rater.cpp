// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCessionRater::TransitCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit cession");
    }
}

double TransitCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCessionRater::baseRate(const TransitCessionInput& in) const {
    const double rate = lookup("TRANSIT_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> TransitCessionRater::validate(const TransitCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double TransitCessionRater::rateDiscount(const TransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CESSION.DISCOUNT", 1.25);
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

double TransitCessionRater::rateLoadingByClass(const TransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CESSION.LOADINGBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCessionRater::rateLoadingByAge(const TransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CESSION.LOADINGBYAGE", 0.85);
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

double TransitCessionRater::rateSurchargeByAge(const TransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CESSION.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCessionRater::rateDiscountByRoute(const TransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CESSION.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
