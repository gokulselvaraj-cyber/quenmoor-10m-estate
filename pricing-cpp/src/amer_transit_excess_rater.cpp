// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitExcessRater::AmerTransitExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit excess");
    }
}

double AmerTransitExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitExcessRater::baseRate(const AmerTransitExcessInput& in) const {
    const double rate = lookup("AMER_TRANSIT_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitExcessRater::validate(const AmerTransitExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerTransitExcessRater::rateExcessForTerm(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.EXCESSFORTERM", 1.25);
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

double AmerTransitExcessRater::rateLoadingByClass(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.LOADINGBYCLASS", 0.85);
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

double AmerTransitExcessRater::rateLoadingForTerm(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.LOADINGFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateBrokerage(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.BROKERAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateCommissionForTerm(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateReserveByRoute(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateSurchargeByAge(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateLoading(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.LOADING", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExcessRater::rateExcessByRoute(const AmerTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCESS.EXCESSBYROUTE", 0.85);
    if (in.container_count > 1000000) {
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
