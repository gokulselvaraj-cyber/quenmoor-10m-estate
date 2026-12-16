// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StoragePremiumRater::StoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage premium");
    }
}

double StoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StoragePremiumRater::baseRate(const StoragePremiumInput& in) const {
    const double rate = lookup("STORAGE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StoragePremiumRater::validate(const StoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double StoragePremiumRater::rateLoadingByRoute(const StoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PREMIUM.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePremiumRater::rateSurchargeForPeril(const StoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PREMIUM.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePremiumRater::rateDiscountForTerm(const StoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PREMIUM.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePremiumRater::rateSurchargeForTerm(const StoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PREMIUM.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePremiumRater::rateDiscountByRoute(const StoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PREMIUM.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
