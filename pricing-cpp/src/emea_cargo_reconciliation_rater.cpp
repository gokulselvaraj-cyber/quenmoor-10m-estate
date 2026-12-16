// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoReconciliationRater::EmeaCargoReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo reconciliation");
    }
}

double EmeaCargoReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoReconciliationRater::baseRate(const EmeaCargoReconciliationInput& in) const {
    const double rate = lookup("EMEA_CARGO_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaCargoReconciliationRater::validate(const EmeaCargoReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaCargoReconciliationRater::rateSurchargeByClass(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReconciliationRater::rateReserveByAge(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.RESERVEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReconciliationRater::rateBrokerageByClass(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReconciliationRater::rateCommissionByClass(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.COMMISSIONBYCLASS", 1.10);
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

double EmeaCargoReconciliationRater::rateBrokerage(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.BROKERAGE", 1.25);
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

double EmeaCargoReconciliationRater::rateLoading(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.LOADING", 1.10);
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

double EmeaCargoReconciliationRater::rateCommission(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.COMMISSION", 1.10);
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

double EmeaCargoReconciliationRater::rateExcessByRoute(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReconciliationRater::rateLoadingByRoute(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.LOADINGBYROUTE", 0.95);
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

double EmeaCargoReconciliationRater::rateSurchargeForTerm(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.SURCHARGEFORTERM", 1.25);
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

double EmeaCargoReconciliationRater::rateExcess(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.EXCESS", 1.00);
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

double EmeaCargoReconciliationRater::rateBrokerageForPeril(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReconciliationRater::rateExcessForPeril(const EmeaCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RECONCILIATION.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
