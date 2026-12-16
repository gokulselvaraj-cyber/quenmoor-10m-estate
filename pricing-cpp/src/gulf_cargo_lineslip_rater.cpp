// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoLineslipRater::GulfCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo lineslip");
    }
}

double GulfCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoLineslipRater::baseRate(const GulfCargoLineslipInput& in) const {
    const double rate = lookup("GULF_CARGO_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfCargoLineslipRater::validate(const GulfCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfCargoLineslipRater::rateReserveByAge(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.RESERVEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoLineslipRater::rateReserveByClass(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.RESERVEBYCLASS", 1.10);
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

double GulfCargoLineslipRater::rateBrokerage(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.BROKERAGE", 1.00);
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

double GulfCargoLineslipRater::rateCommissionByClass(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.COMMISSIONBYCLASS", 1.00);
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

double GulfCargoLineslipRater::rateReserveForPeril(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.RESERVEFORPERIL", 1.10);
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

double GulfCargoLineslipRater::rateSurchargeForTerm(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.SURCHARGEFORTERM", 1.10);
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

double GulfCargoLineslipRater::rateLoading(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.LOADING", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoLineslipRater::rateDiscountForPeril(const GulfCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_LINESLIP.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
