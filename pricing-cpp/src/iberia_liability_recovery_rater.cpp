// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityRecoveryRater::IberiaLiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability recovery");
    }
}

double IberiaLiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityRecoveryRater::baseRate(const IberiaLiabilityRecoveryInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilityRecoveryRater::validate(const IberiaLiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaLiabilityRecoveryRater::rateExcessForPeril(const IberiaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECOVERY.EXCESSFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRecoveryRater::rateExcessByAge(const IberiaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECOVERY.EXCESSBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRecoveryRater::rateSurchargeByClass(const IberiaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECOVERY.SURCHARGEBYCLASS", 1.00);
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

double IberiaLiabilityRecoveryRater::rateReserveByAge(const IberiaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECOVERY.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
