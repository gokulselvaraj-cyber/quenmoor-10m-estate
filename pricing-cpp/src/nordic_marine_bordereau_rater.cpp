// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineBordereauRater::NordicMarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine bordereau");
    }
}

double NordicMarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineBordereauRater::baseRate(const NordicMarineBordereauInput& in) const {
    const double rate = lookup("NORDIC_MARINE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicMarineBordereauRater::validate(const NordicMarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicMarineBordereauRater::rateExcessByAge(const NordicMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BORDEREAU.EXCESSBYAGE", 0.95);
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

double NordicMarineBordereauRater::rateExcessByRoute(const NordicMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BORDEREAU.EXCESSBYROUTE", 0.85);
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

double NordicMarineBordereauRater::rateLevyForTerm(const NordicMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BORDEREAU.LEVYFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBordereauRater::rateLoadingForPeril(const NordicMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BORDEREAU.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
