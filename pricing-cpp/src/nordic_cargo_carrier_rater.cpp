// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCarrierRater::NordicCargoCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo carrier");
    }
}

double NordicCargoCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCarrierRater::baseRate(const NordicCargoCarrierInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoCarrierRater::validate(const NordicCargoCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicCargoCarrierRater::rateLoadingByAge(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateLevyForTerm(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LEVYFORTERM", 0.85);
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

double NordicCargoCarrierRater::rateLevyByRoute(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateLevyForPeril(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateCommission(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.COMMISSION", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateLoadingByClass(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateLevy(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.LEVY", 1.00);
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

double NordicCargoCarrierRater::rateCommissionByAge(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.COMMISSIONBYAGE", 0.85);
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

double NordicCargoCarrierRater::rateDiscount(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.DISCOUNT", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCarrierRater::rateCommissionByClass(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.COMMISSIONBYCLASS", 1.25);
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

double NordicCargoCarrierRater::rateDiscountForTerm(const NordicCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CARRIER.DISCOUNTFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
