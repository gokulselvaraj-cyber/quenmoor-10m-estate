// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageAuditRater::AmerStorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage audit");
    }
}

double AmerStorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageAuditRater::baseRate(const AmerStorageAuditInput& in) const {
    const double rate = lookup("AMER_STORAGE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerStorageAuditRater::validate(const AmerStorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerStorageAuditRater::rateSurchargeForPeril(const AmerStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_AUDIT.SURCHARGEFORPERIL", 1.10);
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

double AmerStorageAuditRater::rateBrokerageForPeril(const AmerStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_AUDIT.BROKERAGEFORPERIL", 0.95);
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

double AmerStorageAuditRater::rateCommission(const AmerStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_AUDIT.COMMISSION", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAuditRater::rateLoading(const AmerStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_AUDIT.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
