// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerAccumulationRater::IberiaBrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker accumulation");
    }
}

double IberiaBrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerAccumulationRater::baseRate(const IberiaBrokerAccumulationInput& in) const {
    const double rate = lookup("IBERIA_BROKER_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaBrokerAccumulationRater::validate(const IberiaBrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaBrokerAccumulationRater::rateCommissionByRoute(const IberiaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ACCUMULATION.COMMISSIONBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAccumulationRater::rateLevyByAge(const IberiaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ACCUMULATION.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAccumulationRater::rateLevyByClass(const IberiaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ACCUMULATION.LEVYBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAccumulationRater::rateBrokerageByAge(const IberiaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ACCUMULATION.BROKERAGEBYAGE", 0.85);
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
