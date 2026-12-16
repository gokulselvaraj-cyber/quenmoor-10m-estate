// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandAuditRater::EmeaInlandAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland audit");
    }
}

double EmeaInlandAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandAuditRater::baseRate(const EmeaInlandAuditInput& in) const {
    const double rate = lookup("EMEA_INLAND_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaInlandAuditRater::validate(const EmeaInlandAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaInlandAuditRater::rateReserveByAge(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.RESERVEBYAGE", 1.00);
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

double EmeaInlandAuditRater::rateExcessByClass(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.EXCESSBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAuditRater::rateLevyByRoute(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.LEVYBYROUTE", 1.25);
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

double EmeaInlandAuditRater::rateCommissionForTerm(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAuditRater::rateBrokerageForPeril(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAuditRater::rateDiscountByAge(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAuditRater::rateReserveForPeril(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.RESERVEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAuditRater::rateSurchargeForTerm(const EmeaInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_AUDIT.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
