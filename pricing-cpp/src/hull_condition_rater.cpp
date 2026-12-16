// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullConditionRater::HullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull condition");
    }
}

double HullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullConditionRater::baseRate(const HullConditionInput& in) const {
    const double rate = lookup("HULL_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> HullConditionRater::validate(const HullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double HullConditionRater::rateCommissionForPeril(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateBrokerageByRoute(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.BROKERAGEBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateDiscountForTerm(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateLoadingByAge(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.LOADINGBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateSurchargeByClass(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.SURCHARGEBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateBrokerageByAge(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateSurchargeForTerm(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateLevyByClass(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.LEVYBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateCommissionByClass(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullConditionRater::rateLoading(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.LOADING", 1.25);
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

double HullConditionRater::rateReserve(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.RESERVE", 1.00);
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

double HullConditionRater::rateCommissionForTerm(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.COMMISSIONFORTERM", 1.10);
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

double HullConditionRater::rateBrokerage(const HullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONDITION.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
