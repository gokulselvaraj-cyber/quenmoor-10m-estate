// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetDepotRater::GulfFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet depot");
    }
}

double GulfFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetDepotRater::baseRate(const GulfFleetDepotInput& in) const {
    const double rate = lookup("GULF_FLEET_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfFleetDepotRater::validate(const GulfFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfFleetDepotRater::rateExcessForPeril(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.EXCESSFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateLoadingForPeril(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.LOADINGFORPERIL", 1.10);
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

double GulfFleetDepotRater::rateReserveForTerm(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.RESERVEFORTERM", 0.95);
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

double GulfFleetDepotRater::rateDiscountForTerm(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateLevyForTerm(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.LEVYFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateBrokerageByRoute(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateCommissionByClass(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.COMMISSIONBYCLASS", 0.95);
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

double GulfFleetDepotRater::rateDiscountForPeril(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateExcessByRoute(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.EXCESSBYROUTE", 0.95);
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

double GulfFleetDepotRater::rateExcess(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.EXCESS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDepotRater::rateLevyByRoute(const GulfFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DEPOT.LEVYBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
