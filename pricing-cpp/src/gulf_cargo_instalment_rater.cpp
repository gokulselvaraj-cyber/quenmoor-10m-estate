// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoInstalmentRater::GulfCargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo instalment");
    }
}

double GulfCargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoInstalmentRater::baseRate(const GulfCargoInstalmentInput& in) const {
    const double rate = lookup("GULF_CARGO_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfCargoInstalmentRater::validate(const GulfCargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfCargoInstalmentRater::rateBrokerageForPeril(const GulfCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSTALMENT.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInstalmentRater::rateDiscountForPeril(const GulfCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSTALMENT.DISCOUNTFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInstalmentRater::rateLevy(const GulfCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSTALMENT.LEVY", 0.85);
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

double GulfCargoInstalmentRater::rateExcessByAge(const GulfCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSTALMENT.EXCESSBYAGE", 0.85);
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

double GulfCargoInstalmentRater::rateReserveByRoute(const GulfCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSTALMENT.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
