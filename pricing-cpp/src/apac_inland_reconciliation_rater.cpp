// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandReconciliationRater::ApacInlandReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland reconciliation");
    }
}

double ApacInlandReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandReconciliationRater::baseRate(const ApacInlandReconciliationInput& in) const {
    const double rate = lookup("APAC_INLAND_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacInlandReconciliationRater::validate(const ApacInlandReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacInlandReconciliationRater::rateExcessForTerm(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.EXCESSFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateBrokerageForTerm(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateLevyByClass(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateLevy(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.LEVY", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateDiscountForTerm(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateReserveForPeril(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.RESERVEFORPERIL", 1.00);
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

double ApacInlandReconciliationRater::rateLevyForPeril(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.LEVYFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateReserveByRoute(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateDiscountByClass(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReconciliationRater::rateExcessByClass(const ApacInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECONCILIATION.EXCESSBYCLASS", 1.25);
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

}  // namespace qnm::pricing
