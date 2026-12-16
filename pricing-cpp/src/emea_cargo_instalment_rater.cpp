// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoInstalmentRater::EmeaCargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo instalment");
    }
}

double EmeaCargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoInstalmentRater::baseRate(const EmeaCargoInstalmentInput& in) const {
    const double rate = lookup("EMEA_CARGO_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaCargoInstalmentRater::validate(const EmeaCargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaCargoInstalmentRater::rateExcessForPeril(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.EXCESSFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInstalmentRater::rateLevy(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.LEVY", 0.85);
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

double EmeaCargoInstalmentRater::rateDiscountByRoute(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInstalmentRater::rateLoadingForTerm(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.LOADINGFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInstalmentRater::rateDiscount(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.DISCOUNT", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInstalmentRater::rateSurcharge(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.SURCHARGE", 0.85);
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

double EmeaCargoInstalmentRater::rateDiscountByAge(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInstalmentRater::rateLoading(const EmeaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSTALMENT.LOADING", 0.95);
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

}  // namespace qnm::pricing
