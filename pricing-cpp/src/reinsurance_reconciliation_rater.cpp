// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceReconciliationRater::ReinsuranceReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance reconciliation");
    }
}

double ReinsuranceReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceReconciliationRater::baseRate(const ReinsuranceReconciliationInput& in) const {
    const double rate = lookup("REINSURANCE_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ReinsuranceReconciliationRater::validate(const ReinsuranceReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ReinsuranceReconciliationRater::rateDiscountByRoute(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.DISCOUNTBYROUTE", 1.25);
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

double ReinsuranceReconciliationRater::rateCommissionForTerm(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.COMMISSIONFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateBrokerageByClass(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.BROKERAGEBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateExcessForPeril(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.EXCESSFORPERIL", 1.10);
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

double ReinsuranceReconciliationRater::rateLevyByRoute(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.LEVYBYROUTE", 0.85);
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

double ReinsuranceReconciliationRater::rateCommissionByRoute(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateReserveByRoute(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.RESERVEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateSurchargeForTerm(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateLoadingByAge(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.LOADINGBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateLevyByAge(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.LEVYBYAGE", 1.00);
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

double ReinsuranceReconciliationRater::rateSurcharge(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.SURCHARGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateExcess(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.EXCESS", 1.10);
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

double ReinsuranceReconciliationRater::rateLevy(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.LEVY", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReconciliationRater::rateCommissionByAge(const ReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RECONCILIATION.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
