// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullAuditRater::IberiaHullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull audit");
    }
}

double IberiaHullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullAuditRater::baseRate(const IberiaHullAuditInput& in) const {
    const double rate = lookup("IBERIA_HULL_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaHullAuditRater::validate(const IberiaHullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaHullAuditRater::rateReserveForTerm(const IberiaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_AUDIT.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAuditRater::rateLevyByClass(const IberiaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_AUDIT.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAuditRater::rateCommission(const IberiaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_AUDIT.COMMISSION", 0.85);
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

double IberiaHullAuditRater::rateCommissionByClass(const IberiaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_AUDIT.COMMISSIONBYCLASS", 0.85);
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

double IberiaHullAuditRater::rateDiscount(const IberiaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_AUDIT.DISCOUNT", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
