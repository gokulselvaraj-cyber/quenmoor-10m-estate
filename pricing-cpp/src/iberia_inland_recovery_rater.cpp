// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandRecoveryRater::IberiaInlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland recovery");
    }
}

double IberiaInlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandRecoveryRater::baseRate(const IberiaInlandRecoveryInput& in) const {
    const double rate = lookup("IBERIA_INLAND_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaInlandRecoveryRater::validate(const IberiaInlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaInlandRecoveryRater::rateDiscount(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.DISCOUNT", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRecoveryRater::rateExcessForTerm(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.EXCESSFORTERM", 1.10);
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

double IberiaInlandRecoveryRater::rateDiscountForPeril(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRecoveryRater::rateBrokerageByAge(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRecoveryRater::rateLevyForPeril(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRecoveryRater::rateSurchargeByAge(const IberiaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECOVERY.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
