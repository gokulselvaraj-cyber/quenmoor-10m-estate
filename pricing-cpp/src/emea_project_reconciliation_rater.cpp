// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectReconciliationRater::EmeaProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project reconciliation");
    }
}

double EmeaProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectReconciliationRater::baseRate(const EmeaProjectReconciliationInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaProjectReconciliationRater::validate(const EmeaProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaProjectReconciliationRater::rateLevyForPeril(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LEVYFORPERIL", 1.10);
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

double EmeaProjectReconciliationRater::rateLevy(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LEVY", 1.25);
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

double EmeaProjectReconciliationRater::rateLoadingByClass(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LOADINGBYCLASS", 0.95);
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

double EmeaProjectReconciliationRater::rateCommissionByAge(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReconciliationRater::rateLoadingByRoute(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LOADINGBYROUTE", 1.10);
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

double EmeaProjectReconciliationRater::rateLevyByClass(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LEVYBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReconciliationRater::rateLoadingForTerm(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LOADINGFORTERM", 0.85);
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

double EmeaProjectReconciliationRater::rateExcessForPeril(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.EXCESSFORPERIL", 1.00);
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

double EmeaProjectReconciliationRater::rateLoadingByAge(const EmeaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECONCILIATION.LOADINGBYAGE", 0.95);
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

}  // namespace qnm::pricing
