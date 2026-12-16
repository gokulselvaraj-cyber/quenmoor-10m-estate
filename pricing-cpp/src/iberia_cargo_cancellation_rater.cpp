// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCancellationRater::IberiaCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo cancellation");
    }
}

double IberiaCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCancellationRater::baseRate(const IberiaCargoCancellationInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoCancellationRater::validate(const IberiaCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaCargoCancellationRater::rateLevy(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.LEVY", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateExcessByClass(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.EXCESSBYCLASS", 1.25);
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

double IberiaCargoCancellationRater::rateExcessForTerm(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.EXCESSFORTERM", 1.00);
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

double IberiaCargoCancellationRater::rateSurchargeForPeril(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.SURCHARGEFORPERIL", 1.10);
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

double IberiaCargoCancellationRater::rateReserveForTerm(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateReserveByClass(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateLevyByClass(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.LEVYBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateLevyByAge(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateCommission(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.COMMISSION", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateDiscountByRoute(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCancellationRater::rateReserve(const IberiaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CANCELLATION.RESERVE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
