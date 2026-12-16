// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoVoyageRater::NordicCargoVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo voyage");
    }
}

double NordicCargoVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoVoyageRater::baseRate(const NordicCargoVoyageInput& in) const {
    const double rate = lookup("NORDIC_CARGO_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicCargoVoyageRater::validate(const NordicCargoVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicCargoVoyageRater::rateLoadingByClass(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LOADINGBYCLASS", 0.85);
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

double NordicCargoVoyageRater::rateReserveByClass(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVoyageRater::rateDiscountByRoute(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.DISCOUNTBYROUTE", 1.00);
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

double NordicCargoVoyageRater::rateLoadingByAge(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LOADINGBYAGE", 1.25);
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

double NordicCargoVoyageRater::rateLoading(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LOADING", 0.95);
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

double NordicCargoVoyageRater::rateLevyForPeril(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LEVYFORPERIL", 1.00);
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

double NordicCargoVoyageRater::rateCommissionForPeril(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.COMMISSIONFORPERIL", 0.95);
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

double NordicCargoVoyageRater::rateLevyForTerm(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LEVYFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVoyageRater::rateExcessByRoute(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVoyageRater::rateReserveForTerm(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.RESERVEFORTERM", 1.25);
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

double NordicCargoVoyageRater::rateLevy(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.LEVY", 1.10);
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

double NordicCargoVoyageRater::rateDiscountForPeril(const NordicCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VOYAGE.DISCOUNTFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
