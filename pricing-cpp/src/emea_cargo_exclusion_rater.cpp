// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoExclusionRater::EmeaCargoExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo exclusion");
    }
}

double EmeaCargoExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoExclusionRater::baseRate(const EmeaCargoExclusionInput& in) const {
    const double rate = lookup("EMEA_CARGO_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaCargoExclusionRater::validate(const EmeaCargoExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaCargoExclusionRater::rateBrokerageByAge(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.BROKERAGEBYAGE", 0.85);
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

double EmeaCargoExclusionRater::rateReserveByClass(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.RESERVEBYCLASS", 1.00);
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

double EmeaCargoExclusionRater::rateDiscountByClass(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExclusionRater::rateReserveForTerm(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.RESERVEFORTERM", 0.85);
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

double EmeaCargoExclusionRater::rateLevyByAge(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.LEVYBYAGE", 1.10);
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

double EmeaCargoExclusionRater::rateExcessForPeril(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.EXCESSFORPERIL", 1.00);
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

double EmeaCargoExclusionRater::rateExcessByClass(const EmeaCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXCLUSION.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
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
