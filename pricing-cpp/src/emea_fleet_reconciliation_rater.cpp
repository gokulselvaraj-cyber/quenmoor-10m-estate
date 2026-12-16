// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetReconciliationRater::EmeaFleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet reconciliation");
    }
}

double EmeaFleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetReconciliationRater::baseRate(const EmeaFleetReconciliationInput& in) const {
    const double rate = lookup("EMEA_FLEET_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaFleetReconciliationRater::validate(const EmeaFleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaFleetReconciliationRater::rateReserve(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.RESERVE", 1.00);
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

double EmeaFleetReconciliationRater::rateSurchargeByRoute(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReconciliationRater::rateLevyForPeril(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.LEVYFORPERIL", 0.95);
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

double EmeaFleetReconciliationRater::rateCommissionByAge(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.COMMISSIONBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReconciliationRater::rateCommission(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.COMMISSION", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReconciliationRater::rateLevyForTerm(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.LEVYFORTERM", 0.95);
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

double EmeaFleetReconciliationRater::rateReserveByRoute(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.RESERVEBYROUTE", 1.00);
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

double EmeaFleetReconciliationRater::rateExcessForPeril(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.EXCESSFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReconciliationRater::rateReserveForTerm(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReconciliationRater::rateExcessByRoute(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.EXCESSBYROUTE", 0.85);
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

double EmeaFleetReconciliationRater::rateDiscountByAge(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.DISCOUNTBYAGE", 1.10);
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

double EmeaFleetReconciliationRater::rateExcessByAge(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.EXCESSBYAGE", 0.85);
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

double EmeaFleetReconciliationRater::rateCommissionForTerm(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.COMMISSIONFORTERM", 1.25);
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

double EmeaFleetReconciliationRater::rateLoadingByAge(const EmeaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECONCILIATION.LOADINGBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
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
