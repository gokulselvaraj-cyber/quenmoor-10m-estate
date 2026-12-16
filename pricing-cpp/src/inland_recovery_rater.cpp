// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandRecoveryRater::InlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland recovery");
    }
}

double InlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandRecoveryRater::baseRate(const InlandRecoveryInput& in) const {
    const double rate = lookup("INLAND_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> InlandRecoveryRater::validate(const InlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double InlandRecoveryRater::rateBrokerageForTerm(const InlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECOVERY.BROKERAGEFORTERM", 0.85);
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

double InlandRecoveryRater::rateDiscountByRoute(const InlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECOVERY.DISCOUNTBYROUTE", 1.25);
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

double InlandRecoveryRater::rateSurchargeForTerm(const InlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECOVERY.SURCHARGEFORTERM", 0.95);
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

double InlandRecoveryRater::rateCommissionByRoute(const InlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECOVERY.COMMISSIONBYROUTE", 1.00);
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
