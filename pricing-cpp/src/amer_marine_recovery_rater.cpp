// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineRecoveryRater::AmerMarineRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine recovery");
    }
}

double AmerMarineRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineRecoveryRater::baseRate(const AmerMarineRecoveryInput& in) const {
    const double rate = lookup("AMER_MARINE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerMarineRecoveryRater::validate(const AmerMarineRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerMarineRecoveryRater::rateCommissionByClass(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.COMMISSIONBYCLASS", 1.00);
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

double AmerMarineRecoveryRater::rateDiscount(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.DISCOUNT", 0.95);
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

double AmerMarineRecoveryRater::rateSurchargeByAge(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.SURCHARGEBYAGE", 1.25);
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

double AmerMarineRecoveryRater::rateSurchargeByRoute(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.SURCHARGEBYROUTE", 0.85);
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

double AmerMarineRecoveryRater::rateExcessByAge(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateBrokerage(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.BROKERAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateLevyForPeril(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.LEVYFORPERIL", 0.85);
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

double AmerMarineRecoveryRater::rateReserve(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.RESERVE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateCommissionForPeril(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateExcessForPeril(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.EXCESSFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateExcess(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.EXCESS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateDiscountForTerm(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRecoveryRater::rateExcessForTerm(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.EXCESSFORTERM", 1.00);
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

double AmerMarineRecoveryRater::rateReserveForTerm(const AmerMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RECOVERY.RESERVEFORTERM", 0.85);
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

}  // namespace qnm::pricing
