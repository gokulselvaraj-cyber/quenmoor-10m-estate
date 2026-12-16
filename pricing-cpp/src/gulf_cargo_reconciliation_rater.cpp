// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoReconciliationRater::GulfCargoReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo reconciliation");
    }
}

double GulfCargoReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoReconciliationRater::baseRate(const GulfCargoReconciliationInput& in) const {
    const double rate = lookup("GULF_CARGO_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfCargoReconciliationRater::validate(const GulfCargoReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfCargoReconciliationRater::rateExcessByAge(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.EXCESSBYAGE", 0.95);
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

double GulfCargoReconciliationRater::rateLevyByClass(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateBrokerageByClass(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.BROKERAGEBYCLASS", 1.25);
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

double GulfCargoReconciliationRater::rateSurchargeByClass(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.SURCHARGEBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateCommissionByAge(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.COMMISSIONBYAGE", 1.25);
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

double GulfCargoReconciliationRater::rateDiscountForTerm(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateDiscountByClass(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.DISCOUNTBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateExcessForTerm(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.EXCESSFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateLevyForPeril(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.LEVYFORPERIL", 0.95);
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

double GulfCargoReconciliationRater::rateCommissionForPeril(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateLevy(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.LEVY", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateExcessForPeril(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReconciliationRater::rateLoading(const GulfCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECONCILIATION.LOADING", 0.85);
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

}  // namespace qnm::pricing
