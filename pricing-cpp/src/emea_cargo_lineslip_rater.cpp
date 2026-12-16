// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoLineslipRater::EmeaCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo lineslip");
    }
}

double EmeaCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoLineslipRater::baseRate(const EmeaCargoLineslipInput& in) const {
    const double rate = lookup("EMEA_CARGO_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaCargoLineslipRater::validate(const EmeaCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaCargoLineslipRater::rateReserveByClass(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.RESERVEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLineslipRater::rateCommissionByAge(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLineslipRater::rateLevyByRoute(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLineslipRater::rateLevyForPeril(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.LEVYFORPERIL", 1.10);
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

double EmeaCargoLineslipRater::rateLoadingByAge(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.LOADINGBYAGE", 1.10);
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

double EmeaCargoLineslipRater::rateDiscountByClass(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLineslipRater::rateReserveByRoute(const EmeaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LINESLIP.RESERVEBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
