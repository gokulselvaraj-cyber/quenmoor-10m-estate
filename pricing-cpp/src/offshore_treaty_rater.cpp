// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreTreatyRater::OffshoreTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore treaty");
    }
}

double OffshoreTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreTreatyRater::baseRate(const OffshoreTreatyInput& in) const {
    const double rate = lookup("OFFSHORE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> OffshoreTreatyRater::validate(const OffshoreTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double OffshoreTreatyRater::rateDiscountForTerm(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.DISCOUNTFORTERM", 1.10);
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

double OffshoreTreatyRater::rateReserve(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.RESERVE", 1.00);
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

double OffshoreTreatyRater::rateSurchargeByAge(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.SURCHARGEBYAGE", 0.95);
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

double OffshoreTreatyRater::rateLevyByClass(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.LEVYBYCLASS", 1.10);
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

double OffshoreTreatyRater::rateLoadingByRoute(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.LOADINGBYROUTE", 1.10);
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

double OffshoreTreatyRater::rateReserveByAge(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.RESERVEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTreatyRater::rateLevy(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.LEVY", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTreatyRater::rateLevyForPeril(const OffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TREATY.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
