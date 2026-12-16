// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandBinderRater::EmeaInlandBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland binder");
    }
}

double EmeaInlandBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandBinderRater::baseRate(const EmeaInlandBinderInput& in) const {
    const double rate = lookup("EMEA_INLAND_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaInlandBinderRater::validate(const EmeaInlandBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaInlandBinderRater::rateReserveByClass(const EmeaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_BINDER.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandBinderRater::rateLevy(const EmeaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_BINDER.LEVY", 0.95);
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

double EmeaInlandBinderRater::rateLevyForPeril(const EmeaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_BINDER.LEVYFORPERIL", 0.95);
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

double EmeaInlandBinderRater::rateReserveByRoute(const EmeaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_BINDER.RESERVEBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandBinderRater::rateLoadingByClass(const EmeaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_BINDER.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
