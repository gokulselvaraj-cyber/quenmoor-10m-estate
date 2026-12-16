// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoAccumulationRater::EmeaCargoAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo accumulation");
    }
}

double EmeaCargoAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoAccumulationRater::baseRate(const EmeaCargoAccumulationInput& in) const {
    const double rate = lookup("EMEA_CARGO_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaCargoAccumulationRater::validate(const EmeaCargoAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaCargoAccumulationRater::rateLoadingForTerm(const EmeaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ACCUMULATION.LOADINGFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAccumulationRater::rateReserveByRoute(const EmeaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ACCUMULATION.RESERVEBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAccumulationRater::rateLoadingByClass(const EmeaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ACCUMULATION.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAccumulationRater::rateLevy(const EmeaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ACCUMULATION.LEVY", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
