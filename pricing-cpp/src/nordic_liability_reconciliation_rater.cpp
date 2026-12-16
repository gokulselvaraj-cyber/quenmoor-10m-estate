// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityReconciliationRater::NordicLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability reconciliation");
    }
}

double NordicLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityReconciliationRater::baseRate(const NordicLiabilityReconciliationInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicLiabilityReconciliationRater::validate(const NordicLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicLiabilityReconciliationRater::rateDiscountForTerm(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReconciliationRater::rateLevyByAge(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.LEVYBYAGE", 1.10);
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

double NordicLiabilityReconciliationRater::rateCommissionForPeril(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.COMMISSIONFORPERIL", 0.95);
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

double NordicLiabilityReconciliationRater::rateLoadingForTerm(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReconciliationRater::rateCommission(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.COMMISSION", 1.10);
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

double NordicLiabilityReconciliationRater::rateLoadingByAge(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.LOADINGBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReconciliationRater::rateDiscountByRoute(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.DISCOUNTBYROUTE", 1.00);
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

double NordicLiabilityReconciliationRater::rateSurchargeByRoute(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReconciliationRater::rateLoadingForPeril(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReconciliationRater::rateDiscountByAge(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.DISCOUNTBYAGE", 1.25);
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

double NordicLiabilityReconciliationRater::rateLoadingByClass(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.LOADINGBYCLASS", 1.10);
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

double NordicLiabilityReconciliationRater::rateReserveByClass(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.RESERVEBYCLASS", 0.95);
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

double NordicLiabilityReconciliationRater::rateCommissionByClass(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.COMMISSIONBYCLASS", 1.10);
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

double NordicLiabilityReconciliationRater::rateReserveForPeril(const NordicLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RECONCILIATION.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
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
