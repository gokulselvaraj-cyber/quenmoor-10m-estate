// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCommissionRater::EmeaHullCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull commission");
    }
}

double EmeaHullCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCommissionRater::baseRate(const EmeaHullCommissionInput& in) const {
    const double rate = lookup("EMEA_HULL_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaHullCommissionRater::validate(const EmeaHullCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaHullCommissionRater::rateLevyForTerm(const EmeaHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COMMISSION.LEVYFORTERM", 1.10);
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

double EmeaHullCommissionRater::rateReserveByAge(const EmeaHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COMMISSION.RESERVEBYAGE", 0.85);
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

double EmeaHullCommissionRater::rateCommissionByRoute(const EmeaHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COMMISSION.COMMISSIONBYROUTE", 0.95);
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

double EmeaHullCommissionRater::rateLevy(const EmeaHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COMMISSION.LEVY", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCommissionRater::rateLoadingForPeril(const EmeaHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COMMISSION.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
