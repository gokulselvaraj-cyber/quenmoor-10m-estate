// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageAccumulationRater::GulfStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage accumulation");
    }
}

double GulfStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageAccumulationRater::baseRate(const GulfStorageAccumulationInput& in) const {
    const double rate = lookup("GULF_STORAGE_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfStorageAccumulationRater::validate(const GulfStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfStorageAccumulationRater::rateExcess(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.EXCESS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateDiscount(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.DISCOUNT", 0.95);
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

double GulfStorageAccumulationRater::rateCommissionByRoute(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.COMMISSIONBYROUTE", 1.10);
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

double GulfStorageAccumulationRater::rateCommissionByClass(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.COMMISSIONBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateReserveByClass(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.RESERVEBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateCommissionForTerm(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateLoadingByRoute(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateReserveForPeril(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateSurchargeForTerm(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.SURCHARGEFORTERM", 1.00);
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

double GulfStorageAccumulationRater::rateSurcharge(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageAccumulationRater::rateLoadingByClass(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.LOADINGBYCLASS", 0.95);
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

double GulfStorageAccumulationRater::rateBrokerageByAge(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.BROKERAGEBYAGE", 0.95);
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

double GulfStorageAccumulationRater::rateLoading(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.LOADING", 1.25);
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

double GulfStorageAccumulationRater::rateCommission(const GulfStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_ACCUMULATION.COMMISSION", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
