// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectConditionRater::AmerProjectConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project condition");
    }
}

double AmerProjectConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectConditionRater::baseRate(const AmerProjectConditionInput& in) const {
    const double rate = lookup("AMER_PROJECT_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerProjectConditionRater::validate(const AmerProjectConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerProjectConditionRater::rateLevyByAge(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.LEVYBYAGE", 0.95);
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

double AmerProjectConditionRater::rateSurchargeByRoute(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectConditionRater::rateLoadingByClass(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectConditionRater::rateBrokerageForPeril(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.BROKERAGEFORPERIL", 1.10);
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

double AmerProjectConditionRater::rateCommissionByAge(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.COMMISSIONBYAGE", 0.95);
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

double AmerProjectConditionRater::rateSurchargeByAge(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectConditionRater::rateDiscountForPeril(const AmerProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONDITION.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
