// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityConditionRater::AmerLiabilityConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability condition");
    }
}

double AmerLiabilityConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityConditionRater::baseRate(const AmerLiabilityConditionInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityConditionRater::validate(const AmerLiabilityConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerLiabilityConditionRater::rateExcessByClass(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.EXCESSBYCLASS", 0.95);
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

double AmerLiabilityConditionRater::rateLoadingByRoute(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.LOADINGBYROUTE", 1.10);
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

double AmerLiabilityConditionRater::rateExcessByRoute(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.EXCESSBYROUTE", 1.25);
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

double AmerLiabilityConditionRater::rateBrokerageByRoute(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.BROKERAGEBYROUTE", 1.10);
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

double AmerLiabilityConditionRater::rateCommissionByClass(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.COMMISSIONBYCLASS", 0.95);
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

double AmerLiabilityConditionRater::rateLoadingByAge(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.LOADINGBYAGE", 1.00);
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

double AmerLiabilityConditionRater::rateCommissionByRoute(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.COMMISSIONBYROUTE", 0.95);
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

double AmerLiabilityConditionRater::rateLevy(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.LEVY", 0.85);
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

double AmerLiabilityConditionRater::rateExcessForTerm(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.EXCESSFORTERM", 0.85);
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

double AmerLiabilityConditionRater::rateLevyByClass(const AmerLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONDITION.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
