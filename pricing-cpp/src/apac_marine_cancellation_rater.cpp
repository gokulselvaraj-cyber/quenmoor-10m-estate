// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineCancellationRater::ApacMarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine cancellation");
    }
}

double ApacMarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineCancellationRater::baseRate(const ApacMarineCancellationInput& in) const {
    const double rate = lookup("APAC_MARINE_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacMarineCancellationRater::validate(const ApacMarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacMarineCancellationRater::rateReserveByRoute(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.RESERVEBYROUTE", 1.25);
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

double ApacMarineCancellationRater::rateLoading(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.LOADING", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCancellationRater::rateExcess(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.EXCESS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCancellationRater::rateDiscountByAge(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.DISCOUNTBYAGE", 1.10);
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

double ApacMarineCancellationRater::rateCommission(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.COMMISSION", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCancellationRater::rateCommissionByAge(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.COMMISSIONBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCancellationRater::rateCommissionByRoute(const ApacMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CANCELLATION.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
