// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerReconciliationRater::GulfBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker reconciliation");
    }
}

double GulfBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerReconciliationRater::baseRate(const GulfBrokerReconciliationInput& in) const {
    const double rate = lookup("GULF_BROKER_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerReconciliationRater::validate(const GulfBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfBrokerReconciliationRater::rateBrokerageForTerm(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.BROKERAGEFORTERM", 1.00);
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

double GulfBrokerReconciliationRater::rateDiscountForTerm(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.DISCOUNTFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerReconciliationRater::rateLevyForTerm(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.LEVYFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerReconciliationRater::rateSurchargeByAge(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.SURCHARGEBYAGE", 0.85);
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

double GulfBrokerReconciliationRater::rateSurchargeByClass(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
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

double GulfBrokerReconciliationRater::rateBrokerageByClass(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerReconciliationRater::rateCommissionByRoute(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.COMMISSIONBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerReconciliationRater::rateCommissionByAge(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.COMMISSIONBYAGE", 1.10);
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

double GulfBrokerReconciliationRater::rateBrokerageByAge(const GulfBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECONCILIATION.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
