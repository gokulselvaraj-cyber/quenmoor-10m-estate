// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitPortRater::TransitPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit port");
    }
}

double TransitPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitPortRater::baseRate(const TransitPortInput& in) const {
    const double rate = lookup("TRANSIT_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> TransitPortRater::validate(const TransitPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double TransitPortRater::rateExcessForPeril(const TransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_PORT.EXCESSFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPortRater::rateLoadingForTerm(const TransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_PORT.LOADINGFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPortRater::rateLevyForTerm(const TransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_PORT.LEVYFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPortRater::rateReserveByClass(const TransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_PORT.RESERVEBYCLASS", 0.95);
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

double TransitPortRater::rateExcessByClass(const TransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_PORT.EXCESSBYCLASS", 0.95);
    if (in.quantity > 1000) {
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
