// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineSalvageRater::AmerMarineSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine salvage");
    }
}

double AmerMarineSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineSalvageRater::baseRate(const AmerMarineSalvageInput& in) const {
    const double rate = lookup("AMER_MARINE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerMarineSalvageRater::validate(const AmerMarineSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerMarineSalvageRater::rateSurchargeForTerm(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.SURCHARGEFORTERM", 1.10);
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

double AmerMarineSalvageRater::rateBrokerageByRoute(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.BROKERAGEBYROUTE", 0.95);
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

double AmerMarineSalvageRater::rateReserveByClass(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.RESERVEBYCLASS", 0.95);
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

double AmerMarineSalvageRater::rateBrokerageByAge(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.BROKERAGEBYAGE", 1.10);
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

double AmerMarineSalvageRater::rateSurcharge(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.SURCHARGE", 0.85);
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

double AmerMarineSalvageRater::rateExcessByClass(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.EXCESSBYCLASS", 1.00);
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

double AmerMarineSalvageRater::rateLoadingForPeril(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.LOADINGFORPERIL", 1.10);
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

double AmerMarineSalvageRater::rateLoadingByAge(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.LOADINGBYAGE", 1.00);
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

double AmerMarineSalvageRater::rateDiscountByClass(const AmerMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SALVAGE.DISCOUNTBYCLASS", 1.25);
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

}  // namespace qnm::pricing
