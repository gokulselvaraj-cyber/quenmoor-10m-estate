// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageAuditRater::EmeaStorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage audit");
    }
}

double EmeaStorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageAuditRater::baseRate(const EmeaStorageAuditInput& in) const {
    const double rate = lookup("EMEA_STORAGE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaStorageAuditRater::validate(const EmeaStorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaStorageAuditRater::rateDiscountForPeril(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAuditRater::rateExcessByRoute(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.EXCESSBYROUTE", 0.95);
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

double EmeaStorageAuditRater::rateLoading(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.LOADING", 0.95);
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

double EmeaStorageAuditRater::rateSurchargeForTerm(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.SURCHARGEFORTERM", 0.95);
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

double EmeaStorageAuditRater::rateLevyForPeril(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.LEVYFORPERIL", 1.25);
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

double EmeaStorageAuditRater::rateSurchargeByClass(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAuditRater::rateLevy(const EmeaStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_AUDIT.LEVY", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
