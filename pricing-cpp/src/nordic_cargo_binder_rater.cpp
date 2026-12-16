// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoBinderRater::NordicCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo binder");
    }
}

double NordicCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoBinderRater::baseRate(const NordicCargoBinderInput& in) const {
    const double rate = lookup("NORDIC_CARGO_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicCargoBinderRater::validate(const NordicCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicCargoBinderRater::rateReserveByClass(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.RESERVEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBinderRater::rateExcessByClass(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBinderRater::rateBrokerageByClass(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBinderRater::rateExcessForPeril(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBinderRater::rateCommissionByAge(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.COMMISSIONBYAGE", 0.85);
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

double NordicCargoBinderRater::rateLoadingForPeril(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBinderRater::rateReserveForTerm(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.RESERVEFORTERM", 1.10);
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

double NordicCargoBinderRater::rateLoadingForTerm(const NordicCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BINDER.LOADINGFORTERM", 1.25);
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

}  // namespace qnm::pricing
