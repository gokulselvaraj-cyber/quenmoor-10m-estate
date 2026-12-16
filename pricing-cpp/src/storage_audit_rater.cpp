// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageAuditRater::StorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage audit");
    }
}

double StorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageAuditRater::baseRate(const StorageAuditInput& in) const {
    const double rate = lookup("STORAGE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StorageAuditRater::validate(const StorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double StorageAuditRater::rateLoadingByRoute(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateBrokerageByAge(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateReserveByRoute(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateLoadingByAge(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateReserveByAge(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.RESERVEBYAGE", 1.10);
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

double StorageAuditRater::rateExcessByClass(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateReserveByClass(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.RESERVEBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateLoadingByClass(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.LOADINGBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateSurchargeForPeril(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.SURCHARGEFORPERIL", 1.10);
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

double StorageAuditRater::rateDiscountByAge(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAuditRater::rateCommissionForTerm(const StorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_AUDIT.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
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
