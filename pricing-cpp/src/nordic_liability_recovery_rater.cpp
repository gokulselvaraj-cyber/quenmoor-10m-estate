// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityRecoveryRater::NordicLiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability recovery");
    }
}

double NordicLiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityRecoveryRater::baseRate(const NordicLiabilityRecoveryInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicLiabilityRecoveryRater::validate(const NordicLiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicLiabilityRecoveryRater::rateLevy(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.LEVY", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRecoveryRater::rateCommissionByAge(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.COMMISSIONBYAGE", 1.25);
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

double NordicLiabilityRecoveryRater::rateReserveForTerm(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRecoveryRater::rateLevyForPeril(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.LEVYFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRecoveryRater::rateReserveByRoute(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.RESERVEBYROUTE", 0.85);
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

double NordicLiabilityRecoveryRater::rateLevyForTerm(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.LEVYFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRecoveryRater::rateBrokerageByRoute(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.BROKERAGEBYROUTE", 0.85);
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

double NordicLiabilityRecoveryRater::rateDiscountByClass(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.DISCOUNTBYCLASS", 1.25);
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

double NordicLiabilityRecoveryRater::rateReserveByClass(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.RESERVEBYCLASS", 1.10);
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

double NordicLiabilityRecoveryRater::rateReserveByAge(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.RESERVEBYAGE", 1.10);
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

double NordicLiabilityRecoveryRater::rateBrokerage(const NordicLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECOVERY.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
