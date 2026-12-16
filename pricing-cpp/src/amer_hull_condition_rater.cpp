// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullConditionRater::AmerHullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull condition");
    }
}

double AmerHullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullConditionRater::baseRate(const AmerHullConditionInput& in) const {
    const double rate = lookup("AMER_HULL_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerHullConditionRater::validate(const AmerHullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerHullConditionRater::rateSurchargeForTerm(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.SURCHARGEFORTERM", 1.25);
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

double AmerHullConditionRater::rateExcessForTerm(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateCommissionByRoute(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.COMMISSIONBYROUTE", 0.95);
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

double AmerHullConditionRater::rateReserveForTerm(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateLoadingByRoute(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateCommissionByClass(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.COMMISSIONBYCLASS", 1.10);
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

double AmerHullConditionRater::rateExcess(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.EXCESS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateExcessForPeril(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.EXCESSFORPERIL", 0.95);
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

double AmerHullConditionRater::rateExcessByClass(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.EXCESSBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateBrokerageForPeril(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateDiscountByClass(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.DISCOUNTBYCLASS", 1.10);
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

double AmerHullConditionRater::rateReserve(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.RESERVE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullConditionRater::rateDiscountByRoute(const AmerHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONDITION.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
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
