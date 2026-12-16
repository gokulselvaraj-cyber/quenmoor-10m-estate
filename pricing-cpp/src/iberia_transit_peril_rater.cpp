// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitPerilRater::IberiaTransitPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit peril");
    }
}

double IberiaTransitPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitPerilRater::baseRate(const IberiaTransitPerilInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitPerilRater::validate(const IberiaTransitPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaTransitPerilRater::rateLevyByAge(const IberiaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PERIL.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPerilRater::rateBrokerageByAge(const IberiaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PERIL.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPerilRater::rateLevyForPeril(const IberiaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PERIL.LEVYFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPerilRater::rateLevyByRoute(const IberiaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PERIL.LEVYBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
