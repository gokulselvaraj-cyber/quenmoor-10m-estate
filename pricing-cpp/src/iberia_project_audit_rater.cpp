// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectAuditRater::IberiaProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project audit");
    }
}

double IberiaProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectAuditRater::baseRate(const IberiaProjectAuditInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaProjectAuditRater::validate(const IberiaProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaProjectAuditRater::rateLevyForTerm(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.LEVYFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateExcess(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.EXCESS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateCommissionForPeril(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateReserveByAge(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateBrokerageForPeril(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateLoadingByClass(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.LOADINGBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAuditRater::rateDiscountByClass(const IberiaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_AUDIT.DISCOUNTBYCLASS", 1.25);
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
