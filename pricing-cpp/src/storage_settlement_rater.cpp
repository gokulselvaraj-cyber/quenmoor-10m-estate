// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageSettlementRater::StorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage settlement");
    }
}

double StorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageSettlementRater::baseRate(const StorageSettlementInput& in) const {
    const double rate = lookup("STORAGE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> StorageSettlementRater::validate(const StorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double StorageSettlementRater::rateExcess(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.EXCESS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSettlementRater::rateExcessForPeril(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.EXCESSFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSettlementRater::rateCommissionByClass(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSettlementRater::rateCommissionByAge(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.COMMISSIONBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSettlementRater::rateReserveByAge(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.RESERVEBYAGE", 1.25);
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

double StorageSettlementRater::rateBrokerageForTerm(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSettlementRater::rateLoadingByAge(const StorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SETTLEMENT.LOADINGBYAGE", 1.00);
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

}  // namespace qnm::pricing
