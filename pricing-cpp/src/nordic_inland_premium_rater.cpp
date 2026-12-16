// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandPremiumRater::NordicInlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland premium");
    }
}

double NordicInlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandPremiumRater::baseRate(const NordicInlandPremiumInput& in) const {
    const double rate = lookup("NORDIC_INLAND_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicInlandPremiumRater::validate(const NordicInlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicInlandPremiumRater::rateReserveByRoute(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.RESERVEBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPremiumRater::rateReserveByAge(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.RESERVEBYAGE", 1.25);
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

double NordicInlandPremiumRater::rateSurchargeByAge(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.SURCHARGEBYAGE", 0.95);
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

double NordicInlandPremiumRater::rateLoadingForTerm(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.LOADINGFORTERM", 0.85);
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

double NordicInlandPremiumRater::rateBrokerageByAge(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPremiumRater::rateDiscountByAge(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.DISCOUNTBYAGE", 1.00);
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

double NordicInlandPremiumRater::rateSurchargeForPeril(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

double NordicInlandPremiumRater::rateBrokerage(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.BROKERAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPremiumRater::rateCommissionByRoute(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPremiumRater::rateLevyForTerm(const NordicInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PREMIUM.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
