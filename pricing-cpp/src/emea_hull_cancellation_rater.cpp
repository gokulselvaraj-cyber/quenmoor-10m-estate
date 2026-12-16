// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCancellationRater::EmeaHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull cancellation");
    }
}

double EmeaHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCancellationRater::baseRate(const EmeaHullCancellationInput& in) const {
    const double rate = lookup("EMEA_HULL_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaHullCancellationRater::validate(const EmeaHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaHullCancellationRater::rateSurchargeForPeril(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.SURCHARGEFORPERIL", 1.25);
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

double EmeaHullCancellationRater::rateLevyForPeril(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.LEVYFORPERIL", 0.85);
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

double EmeaHullCancellationRater::rateCommissionByAge(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCancellationRater::rateCommissionByRoute(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.COMMISSIONBYROUTE", 1.00);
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

double EmeaHullCancellationRater::rateDiscountByRoute(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.DISCOUNTBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCancellationRater::rateLevyByClass(const EmeaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CANCELLATION.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
