// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageSettlementRater::GulfStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage settlement");
    }
}

double GulfStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageSettlementRater::baseRate(const GulfStorageSettlementInput& in) const {
    const double rate = lookup("GULF_STORAGE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfStorageSettlementRater::validate(const GulfStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfStorageSettlementRater::rateCommissionByRoute(const GulfStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SETTLEMENT.COMMISSIONBYROUTE", 0.95);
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

double GulfStorageSettlementRater::rateBrokerageByClass(const GulfStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SETTLEMENT.BROKERAGEBYCLASS", 1.00);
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

double GulfStorageSettlementRater::rateLoadingByClass(const GulfStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SETTLEMENT.LOADINGBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSettlementRater::rateReserveByRoute(const GulfStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SETTLEMENT.RESERVEBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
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
