// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetAuditRater::EmeaFleetAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet audit");
    }
}

double EmeaFleetAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetAuditRater::baseRate(const EmeaFleetAuditInput& in) const {
    const double rate = lookup("EMEA_FLEET_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaFleetAuditRater::validate(const EmeaFleetAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaFleetAuditRater::rateLoadingForPeril(const EmeaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_AUDIT.LOADINGFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAuditRater::rateCommissionByRoute(const EmeaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_AUDIT.COMMISSIONBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAuditRater::rateLevyByAge(const EmeaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_AUDIT.LEVYBYAGE", 1.10);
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

double EmeaFleetAuditRater::rateLevyByClass(const EmeaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_AUDIT.LEVYBYCLASS", 1.10);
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

double EmeaFleetAuditRater::rateLevyByRoute(const EmeaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_AUDIT.LEVYBYROUTE", 1.00);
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
