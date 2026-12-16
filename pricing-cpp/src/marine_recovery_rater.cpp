// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineRecoveryRater::MarineRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine recovery");
    }
}

double MarineRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineRecoveryRater::baseRate(const MarineRecoveryInput& in) const {
    const double rate = lookup("MARINE_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineRecoveryRater::validate(const MarineRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double MarineRecoveryRater::rateDiscountForPeril(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.DISCOUNTFORPERIL", 1.00);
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

double MarineRecoveryRater::rateDiscountByAge(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRecoveryRater::rateBrokerageByRoute(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.BROKERAGEBYROUTE", 1.00);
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

double MarineRecoveryRater::rateDiscountByClass(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRecoveryRater::rateDiscountForTerm(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRecoveryRater::rateLoadingByAge(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.LOADINGBYAGE", 1.10);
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

double MarineRecoveryRater::rateExcessByAge(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.EXCESSBYAGE", 0.85);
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

double MarineRecoveryRater::rateCommissionByClass(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRecoveryRater::rateBrokerage(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.BROKERAGE", 0.85);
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

double MarineRecoveryRater::rateReserveByClass(const MarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RECOVERY.RESERVEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
