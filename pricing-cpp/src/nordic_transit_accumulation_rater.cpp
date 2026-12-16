// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitAccumulationRater::NordicTransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit accumulation");
    }
}

double NordicTransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitAccumulationRater::baseRate(const NordicTransitAccumulationInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicTransitAccumulationRater::validate(const NordicTransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicTransitAccumulationRater::rateExcess(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.EXCESS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAccumulationRater::rateReserveForPeril(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.RESERVEFORPERIL", 1.25);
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

double NordicTransitAccumulationRater::rateDiscount(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAccumulationRater::rateBrokerageByRoute(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAccumulationRater::rateLevyByAge(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.LEVYBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAccumulationRater::rateLevyForTerm(const NordicTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ACCUMULATION.LEVYFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
