// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandConditionRater::ApacInlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland condition");
    }
}

double ApacInlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandConditionRater::baseRate(const ApacInlandConditionInput& in) const {
    const double rate = lookup("APAC_INLAND_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacInlandConditionRater::validate(const ApacInlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacInlandConditionRater::rateBrokerageForTerm(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.BROKERAGEFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandConditionRater::rateLevyForTerm(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.LEVYFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandConditionRater::rateSurchargeByClass(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.SURCHARGEBYCLASS", 0.95);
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

double ApacInlandConditionRater::rateLoadingForPeril(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.LOADINGFORPERIL", 1.10);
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

double ApacInlandConditionRater::rateCommissionByAge(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.COMMISSIONBYAGE", 0.95);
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

double ApacInlandConditionRater::rateDiscountByClass(const ApacInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONDITION.DISCOUNTBYCLASS", 1.25);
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

}  // namespace qnm::pricing
