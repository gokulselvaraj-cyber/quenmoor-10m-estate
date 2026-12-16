// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityReconciliationRater::LiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability reconciliation");
    }
}

double LiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityReconciliationRater::baseRate(const LiabilityReconciliationInput& in) const {
    const double rate = lookup("LIABILITY_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityReconciliationRater::validate(const LiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double LiabilityReconciliationRater::rateDiscountForPeril(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReconciliationRater::rateDiscountByClass(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.DISCOUNTBYCLASS", 0.85);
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

double LiabilityReconciliationRater::rateCommission(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.COMMISSION", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReconciliationRater::rateLevyByRoute(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.LEVYBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReconciliationRater::rateBrokerage(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.BROKERAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReconciliationRater::rateDiscountForTerm(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.DISCOUNTFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReconciliationRater::rateDiscountByAge(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.DISCOUNTBYAGE", 1.00);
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

double LiabilityReconciliationRater::rateSurcharge(const LiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECONCILIATION.SURCHARGE", 1.25);
    if (in.priority > 1000000) {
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
