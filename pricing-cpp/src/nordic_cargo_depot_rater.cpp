// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoDepotRater::NordicCargoDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo depot");
    }
}

double NordicCargoDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoDepotRater::baseRate(const NordicCargoDepotInput& in) const {
    const double rate = lookup("NORDIC_CARGO_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicCargoDepotRater::validate(const NordicCargoDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicCargoDepotRater::rateExcessByClass(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.EXCESSBYCLASS", 0.95);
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

double NordicCargoDepotRater::rateCommissionByClass(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDepotRater::rateDiscount(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.DISCOUNT", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDepotRater::rateLevy(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.LEVY", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDepotRater::rateBrokerageForPeril(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.BROKERAGEFORPERIL", 0.95);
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

double NordicCargoDepotRater::rateLevyByClass(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDepotRater::rateReserveForPeril(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.RESERVEFORPERIL", 0.95);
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

double NordicCargoDepotRater::rateBrokerageByClass(const NordicCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEPOT.BROKERAGEBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
