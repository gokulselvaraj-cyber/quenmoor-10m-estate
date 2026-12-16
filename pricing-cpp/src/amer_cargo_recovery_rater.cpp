// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoRecoveryRater::AmerCargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo recovery");
    }
}

double AmerCargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoRecoveryRater::baseRate(const AmerCargoRecoveryInput& in) const {
    const double rate = lookup("AMER_CARGO_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerCargoRecoveryRater::validate(const AmerCargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerCargoRecoveryRater::rateDiscountByRoute(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRecoveryRater::rateBrokerageForPeril(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.BROKERAGEFORPERIL", 1.10);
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

double AmerCargoRecoveryRater::rateLoadingForTerm(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRecoveryRater::rateLevyByClass(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.LEVYBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRecoveryRater::rateDiscountByClass(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRecoveryRater::rateCommissionByAge(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.COMMISSIONBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRecoveryRater::rateExcessByAge(const AmerCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECOVERY.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
