// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullReconciliationRater::ApacHullReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull reconciliation");
    }
}

double ApacHullReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullReconciliationRater::baseRate(const ApacHullReconciliationInput& in) const {
    const double rate = lookup("APAC_HULL_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullReconciliationRater::validate(const ApacHullReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacHullReconciliationRater::rateBrokerage(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.BROKERAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReconciliationRater::rateBrokerageByClass(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.BROKERAGEBYCLASS", 1.25);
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

double ApacHullReconciliationRater::rateExcessByClass(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.EXCESSBYCLASS", 0.85);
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

double ApacHullReconciliationRater::rateBrokerageForTerm(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.BROKERAGEFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReconciliationRater::rateBrokerageByAge(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReconciliationRater::rateLevyForTerm(const ApacHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECONCILIATION.LEVYFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
