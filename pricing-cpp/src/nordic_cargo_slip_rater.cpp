// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoSlipRater::NordicCargoSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo slip");
    }
}

double NordicCargoSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoSlipRater::baseRate(const NordicCargoSlipInput& in) const {
    const double rate = lookup("NORDIC_CARGO_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoSlipRater::validate(const NordicCargoSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicCargoSlipRater::rateExcessForTerm(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSlipRater::rateExcessForPeril(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.EXCESSFORPERIL", 1.10);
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

double NordicCargoSlipRater::rateExcessByAge(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSlipRater::rateExcess(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.EXCESS", 1.00);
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

double NordicCargoSlipRater::rateReserve(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.RESERVE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSlipRater::rateSurchargeForTerm(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.SURCHARGEFORTERM", 0.85);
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

double NordicCargoSlipRater::rateBrokerage(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.BROKERAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSlipRater::rateCommissionByAge(const NordicCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SLIP.COMMISSIONBYAGE", 1.25);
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
