// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageReserveRater::EmeaStorageReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage reserve");
    }
}

double EmeaStorageReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageReserveRater::baseRate(const EmeaStorageReserveInput& in) const {
    const double rate = lookup("EMEA_STORAGE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageReserveRater::validate(const EmeaStorageReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaStorageReserveRater::rateExcessByAge(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.EXCESSBYAGE", 0.85);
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

double EmeaStorageReserveRater::rateLoadingByRoute(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReserveRater::rateCommission(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.COMMISSION", 0.85);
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

double EmeaStorageReserveRater::rateCommissionForPeril(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReserveRater::rateSurchargeForPeril(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.SURCHARGEFORPERIL", 1.10);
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

double EmeaStorageReserveRater::rateDiscountForTerm(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReserveRater::rateLoadingForTerm(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.LOADINGFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReserveRater::rateSurchargeForTerm(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.SURCHARGEFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReserveRater::rateExcess(const EmeaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RESERVE.EXCESS", 1.25);
    if (in.quantity > 25000000) {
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
