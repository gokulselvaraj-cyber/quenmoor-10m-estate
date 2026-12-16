// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageAccumulationRater::IberiaStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage accumulation");
    }
}

double IberiaStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageAccumulationRater::baseRate(const IberiaStorageAccumulationInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaStorageAccumulationRater::validate(const IberiaStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaStorageAccumulationRater::rateExcessByClass(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.EXCESSBYCLASS", 0.85);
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

double IberiaStorageAccumulationRater::rateSurchargeForTerm(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.SURCHARGEFORTERM", 0.85);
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

double IberiaStorageAccumulationRater::rateLevyForPeril(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.LEVYFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAccumulationRater::rateDiscountForPeril(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAccumulationRater::rateExcess(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.EXCESS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAccumulationRater::rateLevyForTerm(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.LEVYFORTERM", 1.25);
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

double IberiaStorageAccumulationRater::rateCommissionForPeril(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.COMMISSIONFORPERIL", 1.00);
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

double IberiaStorageAccumulationRater::rateDiscountForTerm(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.DISCOUNTFORTERM", 0.95);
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

double IberiaStorageAccumulationRater::rateSurchargeByAge(const IberiaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ACCUMULATION.SURCHARGEBYAGE", 0.85);
    if (in.priority > 1000000) {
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
