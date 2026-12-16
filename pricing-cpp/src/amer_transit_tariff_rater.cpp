// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitTariffRater::AmerTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit tariff");
    }
}

double AmerTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitTariffRater::baseRate(const AmerTransitTariffInput& in) const {
    const double rate = lookup("AMER_TRANSIT_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitTariffRater::validate(const AmerTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerTransitTariffRater::rateSurchargeForPeril(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTariffRater::rateSurcharge(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.SURCHARGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTariffRater::rateLevyByClass(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.LEVYBYCLASS", 0.85);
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

double AmerTransitTariffRater::rateLevyForTerm(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.LEVYFORTERM", 1.10);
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

double AmerTransitTariffRater::rateDiscountForPeril(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.DISCOUNTFORPERIL", 0.95);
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

double AmerTransitTariffRater::rateExcessByRoute(const AmerTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TARIFF.EXCESSBYROUTE", 1.25);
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

}  // namespace qnm::pricing
