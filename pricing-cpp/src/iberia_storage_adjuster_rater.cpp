// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageAdjusterRater::IberiaStorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage adjuster");
    }
}

double IberiaStorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageAdjusterRater::baseRate(const IberiaStorageAdjusterInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageAdjusterRater::validate(const IberiaStorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaStorageAdjusterRater::rateExcessByRoute(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.EXCESSBYROUTE", 1.10);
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

double IberiaStorageAdjusterRater::rateLoadingForTerm(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.LOADINGFORTERM", 0.95);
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

double IberiaStorageAdjusterRater::rateSurchargeForPeril(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.SURCHARGEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAdjusterRater::rateLoadingByRoute(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAdjusterRater::rateReserve(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.RESERVE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAdjusterRater::rateSurchargeByRoute(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.SURCHARGEBYROUTE", 0.85);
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

double IberiaStorageAdjusterRater::rateDiscountByAge(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAdjusterRater::rateSurchargeByAge(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.SURCHARGEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAdjusterRater::rateExcess(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.EXCESS", 0.85);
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

double IberiaStorageAdjusterRater::rateLevyForPeril(const IberiaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ADJUSTER.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
