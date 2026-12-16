// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerRecoveryRater::EmeaBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker recovery");
    }
}

double EmeaBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerRecoveryRater::baseRate(const EmeaBrokerRecoveryInput& in) const {
    const double rate = lookup("EMEA_BROKER_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaBrokerRecoveryRater::validate(const EmeaBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaBrokerRecoveryRater::rateReserve(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.RESERVE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateReserveForPeril(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateBrokerageByClass(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateExcessByRoute(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateLoadingByAge(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.LOADINGBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateDiscount(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.DISCOUNT", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateExcessByClass(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateExcess(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.EXCESS", 1.10);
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

double EmeaBrokerRecoveryRater::rateLoadingByRoute(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.LOADINGBYROUTE", 1.25);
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

double EmeaBrokerRecoveryRater::rateDiscountForTerm(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.DISCOUNTFORTERM", 0.95);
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

double EmeaBrokerRecoveryRater::rateExcessByAge(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRecoveryRater::rateLevyByAge(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.LEVYBYAGE", 1.10);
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

double EmeaBrokerRecoveryRater::rateExcessForPeril(const EmeaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECOVERY.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
