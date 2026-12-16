// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullPremiumRater::HullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull premium");
    }
}

double HullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullPremiumRater::baseRate(const HullPremiumInput& in) const {
    const double rate = lookup("HULL_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullPremiumRater::validate(const HullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double HullPremiumRater::rateLevyByRoute(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateExcessForTerm(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.EXCESSFORTERM", 1.00);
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

double HullPremiumRater::rateCommissionForPeril(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateDiscountByRoute(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateDiscountByAge(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.DISCOUNTBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateDiscount(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.DISCOUNT", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateReserveByClass(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateDiscountByClass(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.DISCOUNTBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPremiumRater::rateLoadingForTerm(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.LOADINGFORTERM", 1.00);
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

double HullPremiumRater::rateExcessForPeril(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.EXCESSFORPERIL", 0.95);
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

double HullPremiumRater::rateLoading(const HullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PREMIUM.LOADING", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
