// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullRecoveryRater::HullRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull recovery");
    }
}

double HullRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullRecoveryRater::baseRate(const HullRecoveryInput& in) const {
    const double rate = lookup("HULL_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> HullRecoveryRater::validate(const HullRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double HullRecoveryRater::rateLevyForPeril(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.LEVYFORPERIL", 1.00);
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

double HullRecoveryRater::rateLoadingForTerm(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.LOADINGFORTERM", 0.95);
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

double HullRecoveryRater::rateCommissionByClass(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRecoveryRater::rateExcessForTerm(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.EXCESSFORTERM", 0.85);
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

double HullRecoveryRater::rateCommissionForPeril(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.COMMISSIONFORPERIL", 1.00);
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

double HullRecoveryRater::rateReserveByAge(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.RESERVEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRecoveryRater::rateBrokerageForTerm(const HullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RECOVERY.BROKERAGEFORTERM", 1.25);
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
