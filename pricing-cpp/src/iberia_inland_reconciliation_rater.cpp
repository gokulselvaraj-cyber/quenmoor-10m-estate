// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandReconciliationRater::IberiaInlandReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland reconciliation");
    }
}

double IberiaInlandReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandReconciliationRater::baseRate(const IberiaInlandReconciliationInput& in) const {
    const double rate = lookup("IBERIA_INLAND_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandReconciliationRater::validate(const IberiaInlandReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaInlandReconciliationRater::rateExcessForPeril(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateCommission(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.COMMISSION", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateLevyByAge(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.LEVYBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateLevy(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.LEVY", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateLevyByClass(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.LEVYBYCLASS", 0.85);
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

double IberiaInlandReconciliationRater::rateCommissionByClass(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateBrokerageForPeril(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.BROKERAGEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateReserveForPeril(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.RESERVEFORPERIL", 1.10);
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

double IberiaInlandReconciliationRater::rateCommissionForPeril(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.COMMISSIONFORPERIL", 0.85);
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

double IberiaInlandReconciliationRater::rateDiscountByAge(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateCommissionByAge(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateBrokerageForTerm(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.BROKERAGEFORTERM", 1.25);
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

double IberiaInlandReconciliationRater::rateBrokerageByClass(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReconciliationRater::rateReserveByClass(const IberiaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RECONCILIATION.RESERVEBYCLASS", 1.00);
    if (in.quantity > 1000) {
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
