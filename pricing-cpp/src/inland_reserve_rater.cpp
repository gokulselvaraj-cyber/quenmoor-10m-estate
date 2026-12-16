// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandReserveRater::InlandReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland reserve");
    }
}

double InlandReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandReserveRater::baseRate(const InlandReserveInput& in) const {
    const double rate = lookup("INLAND_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> InlandReserveRater::validate(const InlandReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double InlandReserveRater::rateLoadingByRoute(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.LOADINGBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReserveRater::rateLevyForPeril(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.LEVYFORPERIL", 1.25);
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

double InlandReserveRater::rateDiscountForPeril(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.DISCOUNTFORPERIL", 0.95);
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

double InlandReserveRater::rateExcessByClass(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.EXCESSBYCLASS", 1.00);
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

double InlandReserveRater::rateDiscountByClass(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.DISCOUNTBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReserveRater::rateCommissionByRoute(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReserveRater::rateLoadingForTerm(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReserveRater::rateLoadingByClass(const InlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RESERVE.LOADINGBYCLASS", 0.85);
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
