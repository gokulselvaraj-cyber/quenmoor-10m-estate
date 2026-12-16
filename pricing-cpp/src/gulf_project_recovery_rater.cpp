// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectRecoveryRater::GulfProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project recovery");
    }
}

double GulfProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectRecoveryRater::baseRate(const GulfProjectRecoveryInput& in) const {
    const double rate = lookup("GULF_PROJECT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfProjectRecoveryRater::validate(const GulfProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfProjectRecoveryRater::rateExcessByClass(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.EXCESSBYCLASS", 1.25);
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

double GulfProjectRecoveryRater::rateCommissionForTerm(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.COMMISSIONFORTERM", 1.00);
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

double GulfProjectRecoveryRater::rateExcessByAge(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.EXCESSBYAGE", 1.25);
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

double GulfProjectRecoveryRater::rateDiscount(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.DISCOUNT", 0.95);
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

double GulfProjectRecoveryRater::rateCommission(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.COMMISSION", 1.25);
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

double GulfProjectRecoveryRater::rateReserveForPeril(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.RESERVEFORPERIL", 1.00);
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

double GulfProjectRecoveryRater::rateBrokerageForTerm(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.BROKERAGEFORTERM", 1.00);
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

double GulfProjectRecoveryRater::rateLoadingForPeril(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.LOADINGFORPERIL", 1.25);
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

double GulfProjectRecoveryRater::rateLevyForTerm(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.LEVYFORTERM", 0.85);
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

double GulfProjectRecoveryRater::rateBrokerageForPeril(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.BROKERAGEFORPERIL", 0.95);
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

double GulfProjectRecoveryRater::rateCommissionByRoute(const GulfProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RECOVERY.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
