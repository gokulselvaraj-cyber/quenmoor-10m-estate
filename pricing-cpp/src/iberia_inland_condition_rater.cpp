// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandConditionRater::IberiaInlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland condition");
    }
}

double IberiaInlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandConditionRater::baseRate(const IberiaInlandConditionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandConditionRater::validate(const IberiaInlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaInlandConditionRater::rateExcessForPeril(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.EXCESSFORPERIL", 1.10);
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

double IberiaInlandConditionRater::rateLoadingForTerm(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandConditionRater::rateLevyByClass(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.LEVYBYCLASS", 0.85);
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

double IberiaInlandConditionRater::rateSurchargeByAge(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandConditionRater::rateBrokerageByClass(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandConditionRater::rateBrokerageForTerm(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandConditionRater::rateDiscountByRoute(const IberiaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CONDITION.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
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
