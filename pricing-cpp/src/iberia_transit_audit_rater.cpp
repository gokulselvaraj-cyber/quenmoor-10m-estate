// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitAuditRater::IberiaTransitAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit audit");
    }
}

double IberiaTransitAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitAuditRater::baseRate(const IberiaTransitAuditInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaTransitAuditRater::validate(const IberiaTransitAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaTransitAuditRater::rateExcessForPeril(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.EXCESSFORPERIL", 0.85);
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

double IberiaTransitAuditRater::rateBrokerageForPeril(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.BROKERAGEFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAuditRater::rateLoading(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.LOADING", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAuditRater::rateSurchargeByClass(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.SURCHARGEBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAuditRater::rateCommission(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.COMMISSION", 1.00);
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

double IberiaTransitAuditRater::rateSurchargeByAge(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAuditRater::rateDiscountForTerm(const IberiaTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_AUDIT.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
