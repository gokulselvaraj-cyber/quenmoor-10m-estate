// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetAuditRater::AmerFleetAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet audit");
    }
}

double AmerFleetAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetAuditRater::baseRate(const AmerFleetAuditInput& in) const {
    const double rate = lookup("AMER_FLEET_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetAuditRater::validate(const AmerFleetAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerFleetAuditRater::rateDiscount(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateExcessByRoute(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateReserveByAge(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.RESERVEBYAGE", 0.85);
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

double AmerFleetAuditRater::rateLevyForTerm(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.LEVYFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateCommissionByAge(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.COMMISSIONBYAGE", 0.95);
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

double AmerFleetAuditRater::rateSurchargeForTerm(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.SURCHARGEFORTERM", 0.85);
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

double AmerFleetAuditRater::rateExcessForTerm(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.EXCESSFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateDiscountByClass(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.DISCOUNTBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateLevyByAge(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.LEVYBYAGE", 1.00);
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

double AmerFleetAuditRater::rateReserveByRoute(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.RESERVEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAuditRater::rateLoadingForTerm(const AmerFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_AUDIT.LOADINGFORTERM", 0.95);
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

}  // namespace qnm::pricing
