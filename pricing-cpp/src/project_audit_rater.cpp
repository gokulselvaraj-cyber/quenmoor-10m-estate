// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectAuditRater::ProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project audit");
    }
}

double ProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectAuditRater::baseRate(const ProjectAuditInput& in) const {
    const double rate = lookup("PROJECT_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ProjectAuditRater::validate(const ProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ProjectAuditRater::rateDiscountByClass(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateExcessForTerm(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateCommissionForPeril(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateBrokerageForTerm(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.BROKERAGEFORTERM", 1.25);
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

double ProjectAuditRater::rateReserve(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.RESERVE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateDiscountByAge(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.DISCOUNTBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateLevyByClass(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateLoadingByAge(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.LOADINGBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateLevyByRoute(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateBrokerage(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.BROKERAGE", 0.85);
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

double ProjectAuditRater::rateLoadingByRoute(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateDiscountForTerm(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAuditRater::rateSurchargeByClass(const ProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_AUDIT.SURCHARGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
