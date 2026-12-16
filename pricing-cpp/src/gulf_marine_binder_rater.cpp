// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineBinderRater::GulfMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine binder");
    }
}

double GulfMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineBinderRater::baseRate(const GulfMarineBinderInput& in) const {
    const double rate = lookup("GULF_MARINE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarineBinderRater::validate(const GulfMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfMarineBinderRater::rateSurchargeByRoute(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.SURCHARGEBYROUTE", 1.00);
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

double GulfMarineBinderRater::rateLevy(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.LEVY", 0.95);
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

double GulfMarineBinderRater::rateLevyByRoute(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.LEVYBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBinderRater::rateSurchargeByAge(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.SURCHARGEBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBinderRater::rateLoadingByClass(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.LOADINGBYCLASS", 1.00);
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

double GulfMarineBinderRater::rateCommissionByRoute(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBinderRater::rateBrokerage(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.BROKERAGE", 1.10);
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

double GulfMarineBinderRater::rateLoading(const GulfMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BINDER.LOADING", 1.25);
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
