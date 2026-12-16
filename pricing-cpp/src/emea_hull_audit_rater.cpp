// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullAuditRater::EmeaHullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull audit");
    }
}

double EmeaHullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullAuditRater::baseRate(const EmeaHullAuditInput& in) const {
    const double rate = lookup("EMEA_HULL_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaHullAuditRater::validate(const EmeaHullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaHullAuditRater::rateLevyByAge(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.LEVYBYAGE", 1.00);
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

double EmeaHullAuditRater::rateLevyByRoute(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.LEVYBYROUTE", 1.00);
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

double EmeaHullAuditRater::rateBrokerageForPeril(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.BROKERAGEFORPERIL", 1.10);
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

double EmeaHullAuditRater::rateSurchargeByRoute(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAuditRater::rateDiscountByAge(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAuditRater::rateLevy(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.LEVY", 0.95);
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

double EmeaHullAuditRater::rateBrokerageForTerm(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAuditRater::rateLoadingForPeril(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.LOADINGFORPERIL", 1.10);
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

double EmeaHullAuditRater::rateCommissionByClass(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.COMMISSIONBYCLASS", 0.95);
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

double EmeaHullAuditRater::rateReserveByClass(const EmeaHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_AUDIT.RESERVEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
