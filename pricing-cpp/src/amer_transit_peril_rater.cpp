// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitPerilRater::AmerTransitPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit peril");
    }
}

double AmerTransitPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitPerilRater::baseRate(const AmerTransitPerilInput& in) const {
    const double rate = lookup("AMER_TRANSIT_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitPerilRater::validate(const AmerTransitPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitPerilRater::rateCommissionByClass(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.COMMISSIONBYCLASS", 0.95);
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

double AmerTransitPerilRater::rateDiscountForTerm(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.DISCOUNTFORTERM", 1.25);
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

double AmerTransitPerilRater::rateReserveByClass(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPerilRater::rateLoadingByClass(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPerilRater::rateSurchargeByRoute(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPerilRater::rateLoadingForTerm(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPerilRater::rateExcessByRoute(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPerilRater::rateCommissionForTerm(const AmerTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PERIL.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
