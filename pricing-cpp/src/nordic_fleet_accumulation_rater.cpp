// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetAccumulationRater::NordicFleetAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet accumulation");
    }
}

double NordicFleetAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetAccumulationRater::baseRate(const NordicFleetAccumulationInput& in) const {
    const double rate = lookup("NORDIC_FLEET_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicFleetAccumulationRater::validate(const NordicFleetAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicFleetAccumulationRater::rateLevyByAge(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.LEVYBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateCommissionByClass(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateBrokerageByRoute(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateCommission(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.COMMISSION", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateDiscountByAge(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateLevyByRoute(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.LEVYBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateReserveByAge(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAccumulationRater::rateExcessForPeril(const NordicFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ACCUMULATION.EXCESSFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
