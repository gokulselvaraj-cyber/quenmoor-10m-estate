// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoReconciliationRater::IberiaCargoReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo reconciliation");
    }
}

double IberiaCargoReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoReconciliationRater::baseRate(const IberiaCargoReconciliationInput& in) const {
    const double rate = lookup("IBERIA_CARGO_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaCargoReconciliationRater::validate(const IberiaCargoReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaCargoReconciliationRater::rateBrokerageForTerm(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.BROKERAGEFORTERM", 1.00);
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

double IberiaCargoReconciliationRater::rateDiscount(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.DISCOUNT", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateReserveForPeril(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateLevyForPeril(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.LEVYFORPERIL", 1.00);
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

double IberiaCargoReconciliationRater::rateSurchargeByRoute(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.SURCHARGEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateLoadingByRoute(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateLevy(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.LEVY", 1.10);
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

double IberiaCargoReconciliationRater::rateDiscountByAge(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.DISCOUNTBYAGE", 0.85);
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

double IberiaCargoReconciliationRater::rateExcessByRoute(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.EXCESSBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateExcessForTerm(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.EXCESSFORTERM", 0.95);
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

double IberiaCargoReconciliationRater::rateReserveByRoute(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.RESERVEBYROUTE", 1.25);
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

double IberiaCargoReconciliationRater::rateLevyByRoute(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.LEVYBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReconciliationRater::rateReserveForTerm(const IberiaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECONCILIATION.RESERVEFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
