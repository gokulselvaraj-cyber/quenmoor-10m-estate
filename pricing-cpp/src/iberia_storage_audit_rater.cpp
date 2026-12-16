// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageAuditRater::IberiaStorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage audit");
    }
}

double IberiaStorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageAuditRater::baseRate(const IberiaStorageAuditInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaStorageAuditRater::validate(const IberiaStorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaStorageAuditRater::rateLevyByRoute(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.LEVYBYROUTE", 1.10);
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

double IberiaStorageAuditRater::rateReserveForTerm(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.RESERVEFORTERM", 1.25);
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

double IberiaStorageAuditRater::rateCommissionByClass(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAuditRater::rateExcessByRoute(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.EXCESSBYROUTE", 1.10);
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

double IberiaStorageAuditRater::rateLoadingForPeril(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.LOADINGFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAuditRater::rateExcessByAge(const IberiaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_AUDIT.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
