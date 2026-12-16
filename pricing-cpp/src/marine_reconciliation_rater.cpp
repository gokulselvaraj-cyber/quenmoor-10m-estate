// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineReconciliationRater::MarineReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine reconciliation");
    }
}

double MarineReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineReconciliationRater::baseRate(const MarineReconciliationInput& in) const {
    const double rate = lookup("MARINE_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineReconciliationRater::validate(const MarineReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double MarineReconciliationRater::rateLevyByClass(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateDiscountByRoute(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateReserve(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.RESERVE", 1.10);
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

double MarineReconciliationRater::rateLoadingByRoute(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateCommission(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.COMMISSION", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateDiscountByAge(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateDiscountByClass(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateExcessForPeril(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.EXCESSFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateReserveByRoute(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReconciliationRater::rateExcess(const MarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECONCILIATION.EXCESS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
