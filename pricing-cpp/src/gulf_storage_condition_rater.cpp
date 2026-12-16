// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageConditionRater::GulfStorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage condition");
    }
}

double GulfStorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageConditionRater::baseRate(const GulfStorageConditionInput& in) const {
    const double rate = lookup("GULF_STORAGE_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfStorageConditionRater::validate(const GulfStorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfStorageConditionRater::rateReserve(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.RESERVE", 0.85);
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

double GulfStorageConditionRater::rateBrokerageByRoute(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.BROKERAGEBYROUTE", 1.00);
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

double GulfStorageConditionRater::rateBrokerage(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.BROKERAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageConditionRater::rateCommissionByRoute(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageConditionRater::rateReserveForPeril(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.RESERVEFORPERIL", 0.85);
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

double GulfStorageConditionRater::rateLoading(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.LOADING", 1.10);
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

double GulfStorageConditionRater::rateReserveByClass(const GulfStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CONDITION.RESERVEBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
