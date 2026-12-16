// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityConditionRater::GulfLiabilityConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability condition");
    }
}

double GulfLiabilityConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityConditionRater::baseRate(const GulfLiabilityConditionInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfLiabilityConditionRater::validate(const GulfLiabilityConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfLiabilityConditionRater::rateCommissionForTerm(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.COMMISSIONFORTERM", 1.00);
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

double GulfLiabilityConditionRater::rateDiscountForTerm(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityConditionRater::rateLevy(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.LEVY", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityConditionRater::rateLevyForPeril(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityConditionRater::rateReserveByAge(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.RESERVEBYAGE", 0.95);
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

double GulfLiabilityConditionRater::rateCommissionForPeril(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.COMMISSIONFORPERIL", 1.00);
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

double GulfLiabilityConditionRater::rateLevyByClass(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityConditionRater::rateCommission(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.COMMISSION", 0.95);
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

double GulfLiabilityConditionRater::rateExcessForTerm(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityConditionRater::rateBrokerage(const GulfLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONDITION.BROKERAGE", 0.85);
    if (in.gross_amount > 1000000) {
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
