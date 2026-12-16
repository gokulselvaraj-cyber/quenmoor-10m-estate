// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityLimitRater::GulfLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability limit");
    }
}

double GulfLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityLimitRater::baseRate(const GulfLiabilityLimitInput& in) const {
    const double rate = lookup("GULF_LIABILITY_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfLiabilityLimitRater::validate(const GulfLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfLiabilityLimitRater::rateReserveForTerm(const GulfLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LIMIT.RESERVEFORTERM", 1.10);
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

double GulfLiabilityLimitRater::rateDiscountByRoute(const GulfLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LIMIT.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLimitRater::rateDiscountByAge(const GulfLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LIMIT.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLimitRater::rateLoadingForPeril(const GulfLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LIMIT.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
