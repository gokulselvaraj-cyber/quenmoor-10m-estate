// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerAccumulationRater::EmeaBrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker accumulation");
    }
}

double EmeaBrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerAccumulationRater::baseRate(const EmeaBrokerAccumulationInput& in) const {
    const double rate = lookup("EMEA_BROKER_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaBrokerAccumulationRater::validate(const EmeaBrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaBrokerAccumulationRater::rateLevyByClass(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.LEVYBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAccumulationRater::rateReserveForTerm(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.RESERVEFORTERM", 1.25);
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

double EmeaBrokerAccumulationRater::rateBrokerageByAge(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAccumulationRater::rateReserveByClass(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.RESERVEBYCLASS", 0.85);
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

double EmeaBrokerAccumulationRater::rateBrokerageByClass(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAccumulationRater::rateDiscount(const EmeaBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ACCUMULATION.DISCOUNT", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
