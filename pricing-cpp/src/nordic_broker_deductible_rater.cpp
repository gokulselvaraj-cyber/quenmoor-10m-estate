// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerDeductibleRater::NordicBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker deductible");
    }
}

double NordicBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerDeductibleRater::baseRate(const NordicBrokerDeductibleInput& in) const {
    const double rate = lookup("NORDIC_BROKER_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicBrokerDeductibleRater::validate(const NordicBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicBrokerDeductibleRater::rateDiscountForTerm(const NordicBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEDUCTIBLE.DISCOUNTFORTERM", 0.95);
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

double NordicBrokerDeductibleRater::rateReserveByClass(const NordicBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEDUCTIBLE.RESERVEBYCLASS", 1.10);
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

double NordicBrokerDeductibleRater::rateBrokerageByRoute(const NordicBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEDUCTIBLE.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDeductibleRater::rateBrokerage(const NordicBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEDUCTIBLE.BROKERAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDeductibleRater::rateBrokerageByAge(const NordicBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEDUCTIBLE.BROKERAGEBYAGE", 1.10);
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
