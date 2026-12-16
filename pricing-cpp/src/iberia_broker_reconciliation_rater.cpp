// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerReconciliationRater::IberiaBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker reconciliation");
    }
}

double IberiaBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerReconciliationRater::baseRate(const IberiaBrokerReconciliationInput& in) const {
    const double rate = lookup("IBERIA_BROKER_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaBrokerReconciliationRater::validate(const IberiaBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaBrokerReconciliationRater::rateLevyForTerm(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.LEVYFORTERM", 1.10);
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

double IberiaBrokerReconciliationRater::rateLevy(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.LEVY", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReconciliationRater::rateBrokerageForTerm(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReconciliationRater::rateLoadingByAge(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.LOADINGBYAGE", 0.95);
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

double IberiaBrokerReconciliationRater::rateCommissionByAge(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.COMMISSIONBYAGE", 1.25);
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

double IberiaBrokerReconciliationRater::rateSurchargeByAge(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.SURCHARGEBYAGE", 0.85);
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

double IberiaBrokerReconciliationRater::rateLevyByClass(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.LEVYBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReconciliationRater::rateLoadingForTerm(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.LOADINGFORTERM", 1.25);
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

double IberiaBrokerReconciliationRater::rateCommissionForPeril(const IberiaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECONCILIATION.COMMISSIONFORPERIL", 1.00);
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
