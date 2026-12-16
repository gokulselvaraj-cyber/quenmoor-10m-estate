// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityRecoveryRater::EmeaLiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability recovery");
    }
}

double EmeaLiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityRecoveryRater::baseRate(const EmeaLiabilityRecoveryInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaLiabilityRecoveryRater::validate(const EmeaLiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaLiabilityRecoveryRater::rateLevy(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.LEVY", 0.95);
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

double EmeaLiabilityRecoveryRater::rateCommissionForTerm(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRecoveryRater::rateDiscountByRoute(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRecoveryRater::rateBrokerage(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.BROKERAGE", 1.25);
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

double EmeaLiabilityRecoveryRater::rateExcessForPeril(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRecoveryRater::rateBrokerageByRoute(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.BROKERAGEBYROUTE", 1.10);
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

double EmeaLiabilityRecoveryRater::rateSurchargeForPeril(const EmeaLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECOVERY.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
