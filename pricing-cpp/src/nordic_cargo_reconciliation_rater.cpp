// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoReconciliationRater::NordicCargoReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo reconciliation");
    }
}

double NordicCargoReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoReconciliationRater::baseRate(const NordicCargoReconciliationInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoReconciliationRater::validate(const NordicCargoReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicCargoReconciliationRater::rateReserveForPeril(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.RESERVEFORPERIL", 0.85);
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

double NordicCargoReconciliationRater::rateReserveByRoute(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReconciliationRater::rateSurchargeByClass(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReconciliationRater::rateReserveByClass(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReconciliationRater::rateCommissionForPeril(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReconciliationRater::rateLoadingByClass(const NordicCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECONCILIATION.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
