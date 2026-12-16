// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectRecoveryRater::IberiaProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project recovery");
    }
}

double IberiaProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectRecoveryRater::baseRate(const IberiaProjectRecoveryInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaProjectRecoveryRater::validate(const IberiaProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaProjectRecoveryRater::rateDiscountForPeril(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.DISCOUNTFORPERIL", 0.95);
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

double IberiaProjectRecoveryRater::rateExcessForPeril(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.EXCESSFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRecoveryRater::rateDiscount(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.DISCOUNT", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRecoveryRater::rateBrokerageForTerm(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRecoveryRater::rateExcessByRoute(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.EXCESSBYROUTE", 1.00);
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

double IberiaProjectRecoveryRater::rateDiscountForTerm(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.DISCOUNTFORTERM", 1.10);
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

double IberiaProjectRecoveryRater::rateLevyForTerm(const IberiaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECOVERY.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
