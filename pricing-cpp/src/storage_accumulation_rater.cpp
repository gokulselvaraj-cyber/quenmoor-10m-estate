// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageAccumulationRater::StorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage accumulation");
    }
}

double StorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageAccumulationRater::baseRate(const StorageAccumulationInput& in) const {
    const double rate = lookup("STORAGE_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> StorageAccumulationRater::validate(const StorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double StorageAccumulationRater::rateLoadingForPeril(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.LOADINGFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateExcessForPeril(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateReserveForTerm(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.RESERVEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateCommission(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.COMMISSION", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateSurchargeByAge(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.SURCHARGEBYAGE", 0.95);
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

double StorageAccumulationRater::rateExcessForTerm(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.EXCESSFORTERM", 0.85);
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

double StorageAccumulationRater::rateLoading(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.LOADING", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateBrokerageByClass(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateLoadingForTerm(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAccumulationRater::rateSurchargeByRoute(const StorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ACCUMULATION.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
