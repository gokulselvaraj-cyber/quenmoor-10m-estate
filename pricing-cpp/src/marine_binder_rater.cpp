// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineBinderRater::MarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine binder");
    }
}

double MarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineBinderRater::baseRate(const MarineBinderInput& in) const {
    const double rate = lookup("MARINE_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> MarineBinderRater::validate(const MarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double MarineBinderRater::rateExcessByAge(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.EXCESSBYAGE", 0.85);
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

double MarineBinderRater::rateLoadingByAge(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.LOADINGBYAGE", 0.95);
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

double MarineBinderRater::rateLevy(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.LEVY", 1.10);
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

double MarineBinderRater::rateLoadingForPeril(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBinderRater::rateExcessForTerm(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.EXCESSFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBinderRater::rateSurchargeByClass(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.SURCHARGEBYCLASS", 1.25);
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

double MarineBinderRater::rateReserveByRoute(const MarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BINDER.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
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
