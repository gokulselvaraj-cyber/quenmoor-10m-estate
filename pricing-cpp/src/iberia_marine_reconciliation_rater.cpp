// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineReconciliationRater::IberiaMarineReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine reconciliation");
    }
}

double IberiaMarineReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineReconciliationRater::baseRate(const IberiaMarineReconciliationInput& in) const {
    const double rate = lookup("IBERIA_MARINE_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaMarineReconciliationRater::validate(const IberiaMarineReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaMarineReconciliationRater::rateSurchargeForTerm(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.SURCHARGEFORTERM", 1.00);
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

double IberiaMarineReconciliationRater::rateReserveByAge(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.RESERVEBYAGE", 1.25);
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

double IberiaMarineReconciliationRater::rateLoadingByClass(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReconciliationRater::rateReserveByRoute(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.RESERVEBYROUTE", 0.85);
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

double IberiaMarineReconciliationRater::rateExcessByAge(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.EXCESSBYAGE", 1.10);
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

double IberiaMarineReconciliationRater::rateSurcharge(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.SURCHARGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReconciliationRater::rateCommissionByRoute(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReconciliationRater::rateReserveForTerm(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.RESERVEFORTERM", 0.85);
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

double IberiaMarineReconciliationRater::rateExcessByClass(const IberiaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RECONCILIATION.EXCESSBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
