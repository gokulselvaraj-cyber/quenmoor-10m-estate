// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceReconciliationRater::ApacReinsuranceReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance reconciliation");
    }
}

double ApacReinsuranceReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceReconciliationRater::baseRate(const ApacReinsuranceReconciliationInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacReinsuranceReconciliationRater::validate(const ApacReinsuranceReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacReinsuranceReconciliationRater::rateReserve(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.RESERVE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReconciliationRater::rateExcessByAge(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.EXCESSBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReconciliationRater::rateSurchargeByAge(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReconciliationRater::rateLoadingByRoute(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.LOADINGBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReconciliationRater::rateExcessForPeril(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.EXCESSFORPERIL", 0.95);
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

double ApacReinsuranceReconciliationRater::rateDiscount(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.DISCOUNT", 1.25);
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

double ApacReinsuranceReconciliationRater::rateLevy(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.LEVY", 0.85);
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

double ApacReinsuranceReconciliationRater::rateExcessByRoute(const ApacReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECONCILIATION.EXCESSBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
