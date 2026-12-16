// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerConditionRater::EmeaBrokerConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker condition");
    }
}

double EmeaBrokerConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerConditionRater::baseRate(const EmeaBrokerConditionInput& in) const {
    const double rate = lookup("EMEA_BROKER_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaBrokerConditionRater::validate(const EmeaBrokerConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaBrokerConditionRater::rateReserveByAge(const EmeaBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONDITION.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerConditionRater::rateLevyByClass(const EmeaBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONDITION.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerConditionRater::rateCommissionByAge(const EmeaBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONDITION.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerConditionRater::rateBrokerageByClass(const EmeaBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONDITION.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerConditionRater::rateBrokerageByRoute(const EmeaBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONDITION.BROKERAGEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
