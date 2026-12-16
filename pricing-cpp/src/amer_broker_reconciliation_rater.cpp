// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerReconciliationRater::AmerBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker reconciliation");
    }
}

double AmerBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerReconciliationRater::baseRate(const AmerBrokerReconciliationInput& in) const {
    const double rate = lookup("AMER_BROKER_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerBrokerReconciliationRater::validate(const AmerBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerBrokerReconciliationRater::rateLoadingForPeril(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.LOADINGFORPERIL", 0.85);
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

double AmerBrokerReconciliationRater::rateCommissionByClass(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReconciliationRater::rateSurchargeForPeril(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.SURCHARGEFORPERIL", 0.85);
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

double AmerBrokerReconciliationRater::rateSurcharge(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.SURCHARGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReconciliationRater::rateCommissionForTerm(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.COMMISSIONFORTERM", 0.95);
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

double AmerBrokerReconciliationRater::rateExcessForTerm(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.EXCESSFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReconciliationRater::rateExcessByAge(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.EXCESSBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReconciliationRater::rateSurchargeByClass(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReconciliationRater::rateSurchargeForTerm(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.SURCHARGEFORTERM", 1.10);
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

double AmerBrokerReconciliationRater::rateCommissionForPeril(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.COMMISSIONFORPERIL", 1.00);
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

double AmerBrokerReconciliationRater::rateDiscountByAge(const AmerBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECONCILIATION.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
