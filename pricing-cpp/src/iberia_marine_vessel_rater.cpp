// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineVesselRater::IberiaMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine vessel");
    }
}

double IberiaMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineVesselRater::baseRate(const IberiaMarineVesselInput& in) const {
    const double rate = lookup("IBERIA_MARINE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaMarineVesselRater::validate(const IberiaMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaMarineVesselRater::rateLevyByClass(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.LEVYBYCLASS", 0.85);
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

double IberiaMarineVesselRater::rateDiscountByRoute(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.DISCOUNTBYROUTE", 1.10);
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

double IberiaMarineVesselRater::rateLevyByAge(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.LEVYBYAGE", 1.00);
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

double IberiaMarineVesselRater::rateCommissionByRoute(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.COMMISSIONBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineVesselRater::rateDiscountForTerm(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.DISCOUNTFORTERM", 0.95);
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

double IberiaMarineVesselRater::rateLoadingByAge(const IberiaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VESSEL.LOADINGBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
