// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageAuditRater::NordicStorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage audit");
    }
}

double NordicStorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageAuditRater::baseRate(const NordicStorageAuditInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicStorageAuditRater::validate(const NordicStorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicStorageAuditRater::rateDiscountForPeril(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAuditRater::rateDiscountForTerm(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.DISCOUNTFORTERM", 1.25);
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

double NordicStorageAuditRater::rateBrokerage(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.BROKERAGE", 1.25);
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

double NordicStorageAuditRater::rateLoadingForTerm(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAuditRater::rateDiscount(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.DISCOUNT", 1.00);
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

double NordicStorageAuditRater::rateCommissionForPeril(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAuditRater::rateCommissionForTerm(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.COMMISSIONFORTERM", 0.85);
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

double NordicStorageAuditRater::rateLevyForTerm(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.LEVYFORTERM", 1.00);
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

double NordicStorageAuditRater::rateDiscountByAge(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAuditRater::rateLoadingByClass(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.LOADINGBYCLASS", 1.00);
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

double NordicStorageAuditRater::rateLevyByRoute(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.LEVYBYROUTE", 1.25);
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

double NordicStorageAuditRater::rateBrokerageByAge(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAuditRater::rateReserve(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.RESERVE", 1.25);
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

double NordicStorageAuditRater::rateBrokerageByClass(const NordicStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_AUDIT.BROKERAGEBYCLASS", 0.95);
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
