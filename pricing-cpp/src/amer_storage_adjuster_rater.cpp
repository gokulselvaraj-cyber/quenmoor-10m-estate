// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageAdjusterRater::AmerStorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage adjuster");
    }
}

double AmerStorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageAdjusterRater::baseRate(const AmerStorageAdjusterInput& in) const {
    const double rate = lookup("AMER_STORAGE_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStorageAdjusterRater::validate(const AmerStorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerStorageAdjusterRater::rateLevy(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.LEVY", 0.95);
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

double AmerStorageAdjusterRater::rateLevyByRoute(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.LEVYBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAdjusterRater::rateReserveForTerm(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.RESERVEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAdjusterRater::rateSurchargeByClass(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.SURCHARGEBYCLASS", 1.00);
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

double AmerStorageAdjusterRater::rateSurcharge(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.SURCHARGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAdjusterRater::rateDiscountByClass(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAdjusterRater::rateDiscountForTerm(const AmerStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ADJUSTER.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
