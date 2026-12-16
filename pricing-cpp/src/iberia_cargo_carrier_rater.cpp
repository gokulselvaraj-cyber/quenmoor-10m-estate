// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCarrierRater::IberiaCargoCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo carrier");
    }
}

double IberiaCargoCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCarrierRater::baseRate(const IberiaCargoCarrierInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoCarrierRater::validate(const IberiaCargoCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaCargoCarrierRater::rateReserveForPeril(const IberiaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CARRIER.RESERVEFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCarrierRater::rateExcessByAge(const IberiaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CARRIER.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCarrierRater::rateBrokerageByRoute(const IberiaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CARRIER.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCarrierRater::rateSurcharge(const IberiaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CARRIER.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCarrierRater::rateSurchargeByClass(const IberiaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CARRIER.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
