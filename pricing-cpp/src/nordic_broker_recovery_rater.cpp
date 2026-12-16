// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerRecoveryRater::NordicBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker recovery");
    }
}

double NordicBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerRecoveryRater::baseRate(const NordicBrokerRecoveryInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicBrokerRecoveryRater::validate(const NordicBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicBrokerRecoveryRater::rateDiscountForTerm(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.DISCOUNTFORTERM", 1.10);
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

double NordicBrokerRecoveryRater::rateDiscount(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.DISCOUNT", 0.85);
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

double NordicBrokerRecoveryRater::rateCommissionByRoute(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.COMMISSIONBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRecoveryRater::rateLevyByRoute(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRecoveryRater::rateLevyByAge(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.LEVYBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRecoveryRater::rateLevy(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.LEVY", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRecoveryRater::rateLevyForTerm(const NordicBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECOVERY.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
