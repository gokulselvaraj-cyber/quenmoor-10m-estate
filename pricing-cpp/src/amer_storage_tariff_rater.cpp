// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageTariffRater::AmerStorageTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage tariff");
    }
}

double AmerStorageTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageTariffRater::baseRate(const AmerStorageTariffInput& in) const {
    const double rate = lookup("AMER_STORAGE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerStorageTariffRater::validate(const AmerStorageTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerStorageTariffRater::rateSurchargeByAge(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.SURCHARGEBYAGE", 0.95);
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

double AmerStorageTariffRater::rateCommissionForPeril(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTariffRater::rateCommissionByRoute(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.COMMISSIONBYROUTE", 1.25);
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

double AmerStorageTariffRater::rateLoadingByRoute(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.LOADINGBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTariffRater::rateExcessByAge(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.EXCESSBYAGE", 1.25);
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

double AmerStorageTariffRater::rateLoadingByClass(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTariffRater::rateLevy(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.LEVY", 0.85);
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

double AmerStorageTariffRater::rateLevyByAge(const AmerStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TARIFF.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
