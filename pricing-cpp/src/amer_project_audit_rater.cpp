// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectAuditRater::AmerProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project audit");
    }
}

double AmerProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectAuditRater::baseRate(const AmerProjectAuditInput& in) const {
    const double rate = lookup("AMER_PROJECT_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerProjectAuditRater::validate(const AmerProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerProjectAuditRater::rateCommission(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.COMMISSION", 0.85);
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

double AmerProjectAuditRater::rateLoadingByClass(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.LOADINGBYCLASS", 1.25);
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

double AmerProjectAuditRater::rateDiscountForTerm(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectAuditRater::rateLoading(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.LOADING", 0.95);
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

double AmerProjectAuditRater::rateBrokerageByClass(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.BROKERAGEBYCLASS", 1.10);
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

double AmerProjectAuditRater::rateDiscountByClass(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.DISCOUNTBYCLASS", 1.25);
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

double AmerProjectAuditRater::rateCommissionByRoute(const AmerProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_AUDIT.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
