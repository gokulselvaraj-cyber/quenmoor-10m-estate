// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandConditionRater::NordicInlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland condition");
    }
}

double NordicInlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandConditionRater::baseRate(const NordicInlandConditionInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicInlandConditionRater::validate(const NordicInlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicInlandConditionRater::rateSurchargeForTerm(const NordicInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONDITION.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandConditionRater::rateBrokerageForPeril(const NordicInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONDITION.BROKERAGEFORPERIL", 0.85);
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

double NordicInlandConditionRater::rateCommissionByClass(const NordicInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONDITION.COMMISSIONBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandConditionRater::rateSurchargeByRoute(const NordicInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONDITION.SURCHARGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
