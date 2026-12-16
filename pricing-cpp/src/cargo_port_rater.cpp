// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoPortRater::CargoPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo port");
    }
}

double CargoPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoPortRater::baseRate(const CargoPortInput& in) const {
    const double rate = lookup("CARGO_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> CargoPortRater::validate(const CargoPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double CargoPortRater::rateDiscountByClass(const CargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PORT.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPortRater::rateLoadingByAge(const CargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PORT.LOADINGBYAGE", 1.10);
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

double CargoPortRater::rateCommissionByAge(const CargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PORT.COMMISSIONBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPortRater::rateReserveForPeril(const CargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PORT.RESERVEFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPortRater::rateReserveByRoute(const CargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PORT.RESERVEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
