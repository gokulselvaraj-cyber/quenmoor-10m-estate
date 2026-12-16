// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoConditionRater::ApacCargoConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo condition");
    }
}

double ApacCargoConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoConditionRater::baseRate(const ApacCargoConditionInput& in) const {
    const double rate = lookup("APAC_CARGO_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoConditionRater::validate(const ApacCargoConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacCargoConditionRater::rateBrokerageForTerm(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.BROKERAGEFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateLevyByRoute(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateBrokerageByAge(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateCommissionByRoute(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateDiscountForTerm(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.DISCOUNTFORTERM", 0.85);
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

double ApacCargoConditionRater::rateCommission(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.COMMISSION", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateSurcharge(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.SURCHARGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateBrokerageByClass(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.BROKERAGEBYCLASS", 0.95);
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

double ApacCargoConditionRater::rateCommissionForTerm(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.COMMISSIONFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoConditionRater::rateCommissionByAge(const ApacCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONDITION.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
