// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerExcessRater::EmeaBrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker excess");
    }
}

double EmeaBrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerExcessRater::baseRate(const EmeaBrokerExcessInput& in) const {
    const double rate = lookup("EMEA_BROKER_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaBrokerExcessRater::validate(const EmeaBrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaBrokerExcessRater::rateReserveForPeril(const EmeaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCESS.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExcessRater::rateLoadingByAge(const EmeaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCESS.LOADINGBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExcessRater::rateExcessForPeril(const EmeaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCESS.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExcessRater::rateDiscountByAge(const EmeaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCESS.DISCOUNTBYAGE", 0.95);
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

}  // namespace qnm::pricing
