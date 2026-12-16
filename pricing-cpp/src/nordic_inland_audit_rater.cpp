// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandAuditRater::NordicInlandAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland audit");
    }
}

double NordicInlandAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandAuditRater::baseRate(const NordicInlandAuditInput& in) const {
    const double rate = lookup("NORDIC_INLAND_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicInlandAuditRater::validate(const NordicInlandAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicInlandAuditRater::rateLevyByClass(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAuditRater::rateReserve(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.RESERVE", 1.10);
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

double NordicInlandAuditRater::rateBrokerageForPeril(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAuditRater::rateReserveByClass(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.RESERVEBYCLASS", 1.25);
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

double NordicInlandAuditRater::rateExcess(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.EXCESS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAuditRater::rateReserveForPeril(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAuditRater::rateCommissionByRoute(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.COMMISSIONBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAuditRater::rateLoadingByClass(const NordicInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_AUDIT.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
