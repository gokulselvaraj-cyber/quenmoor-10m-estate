// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshorePremiumRater::OffshorePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore premium");
    }
}

double OffshorePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshorePremiumRater::baseRate(const OffshorePremiumInput& in) const {
    const double rate = lookup("OFFSHORE_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshorePremiumRater::validate(const OffshorePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double OffshorePremiumRater::rateLoadingForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.LOADINGFORPERIL", 1.10);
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

double OffshorePremiumRater::rateExcessForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePremiumRater::rateSurchargeForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

double OffshorePremiumRater::rateDiscountByAge(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePremiumRater::rateDiscount(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.DISCOUNT", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePremiumRater::rateLevyForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.LEVYFORPERIL", 0.85);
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

double OffshorePremiumRater::rateBrokerageForTerm(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.BROKERAGEFORTERM", 1.10);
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

double OffshorePremiumRater::rateLoadingByClass(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.LOADINGBYCLASS", 1.25);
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

double OffshorePremiumRater::rateReserveByAge(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.RESERVEBYAGE", 0.95);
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

double OffshorePremiumRater::rateReserveForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePremiumRater::rateBrokerageForPeril(const OffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PREMIUM.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
