// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineAuditRater::NordicMarineAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine audit");
    }
}

double NordicMarineAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineAuditRater::baseRate(const NordicMarineAuditInput& in) const {
    const double rate = lookup("NORDIC_MARINE_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineAuditRater::validate(const NordicMarineAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicMarineAuditRater::rateExcess(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.EXCESS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAuditRater::rateCommissionByRoute(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.COMMISSIONBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAuditRater::rateDiscountForPeril(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.DISCOUNTFORPERIL", 0.95);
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

double NordicMarineAuditRater::rateCommissionByClass(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAuditRater::rateReserveByRoute(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.RESERVEBYROUTE", 1.10);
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

double NordicMarineAuditRater::rateLoadingByClass(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.LOADINGBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAuditRater::rateLevyByAge(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.LEVYBYAGE", 1.10);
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

double NordicMarineAuditRater::rateBrokerageByRoute(const NordicMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_AUDIT.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
