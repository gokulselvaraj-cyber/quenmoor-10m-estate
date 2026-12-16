// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectPremiumRater::EmeaProjectPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project premium");
    }
}

double EmeaProjectPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectPremiumRater::baseRate(const EmeaProjectPremiumInput& in) const {
    const double rate = lookup("EMEA_PROJECT_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectPremiumRater::validate(const EmeaProjectPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaProjectPremiumRater::rateLoadingByAge(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.LOADINGBYAGE", 1.10);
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

double EmeaProjectPremiumRater::rateSurchargeByAge(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.SURCHARGEBYAGE", 0.95);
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

double EmeaProjectPremiumRater::rateLevyByClass(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.LEVYBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPremiumRater::rateLevy(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.LEVY", 1.25);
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

double EmeaProjectPremiumRater::rateLevyForTerm(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.LEVYFORTERM", 1.10);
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

double EmeaProjectPremiumRater::rateExcessByAge(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.EXCESSBYAGE", 1.00);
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

double EmeaProjectPremiumRater::rateExcessForTerm(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.EXCESSFORTERM", 1.10);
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

double EmeaProjectPremiumRater::rateBrokerageForPeril(const EmeaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PREMIUM.BROKERAGEFORPERIL", 0.95);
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
