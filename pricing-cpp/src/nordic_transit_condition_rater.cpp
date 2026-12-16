// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitConditionRater::NordicTransitConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit condition");
    }
}

double NordicTransitConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitConditionRater::baseRate(const NordicTransitConditionInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicTransitConditionRater::validate(const NordicTransitConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicTransitConditionRater::rateLoadingForPeril(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.LOADINGFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitConditionRater::rateExcessForTerm(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.EXCESSFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitConditionRater::rateBrokerageForTerm(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.BROKERAGEFORTERM", 0.95);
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

double NordicTransitConditionRater::rateCommission(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.COMMISSION", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitConditionRater::rateCommissionForPeril(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.COMMISSIONFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitConditionRater::rateLoadingForTerm(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.LOADINGFORTERM", 0.85);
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

double NordicTransitConditionRater::rateBrokerageForPeril(const NordicTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONDITION.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
