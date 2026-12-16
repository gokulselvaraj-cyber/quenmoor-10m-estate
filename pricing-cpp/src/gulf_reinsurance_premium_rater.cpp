// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsurancePremiumRater::GulfReinsurancePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance premium");
    }
}

double GulfReinsurancePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsurancePremiumRater::baseRate(const GulfReinsurancePremiumInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfReinsurancePremiumRater::validate(const GulfReinsurancePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfReinsurancePremiumRater::rateCommission(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.COMMISSION", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePremiumRater::rateLevyForTerm(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.LEVYFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePremiumRater::rateExcessForPeril(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePremiumRater::rateSurchargeForTerm(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.SURCHARGEFORTERM", 1.25);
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

double GulfReinsurancePremiumRater::rateDiscountForPeril(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePremiumRater::rateLevyForPeril(const GulfReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PREMIUM.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
