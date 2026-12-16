// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoLineslipRater::CargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo lineslip");
    }
}

double CargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoLineslipRater::baseRate(const CargoLineslipInput& in) const {
    const double rate = lookup("CARGO_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> CargoLineslipRater::validate(const CargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double CargoLineslipRater::rateLevyByAge(const CargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LINESLIP.LEVYBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLineslipRater::rateLoading(const CargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LINESLIP.LOADING", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLineslipRater::rateExcessByClass(const CargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LINESLIP.EXCESSBYCLASS", 1.00);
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

double CargoLineslipRater::rateBrokerageForPeril(const CargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LINESLIP.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLineslipRater::rateBrokerageByRoute(const CargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LINESLIP.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
