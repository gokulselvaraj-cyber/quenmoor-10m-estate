// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStoragePremiumRater::AmerStoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage premium");
    }
}

double AmerStoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStoragePremiumRater::baseRate(const AmerStoragePremiumInput& in) const {
    const double rate = lookup("AMER_STORAGE_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerStoragePremiumRater::validate(const AmerStoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerStoragePremiumRater::rateCommissionForTerm(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateReserve(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.RESERVE", 0.95);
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

double AmerStoragePremiumRater::rateReserveForTerm(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateDiscountForTerm(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.DISCOUNTFORTERM", 0.95);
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

double AmerStoragePremiumRater::rateBrokerage(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.BROKERAGE", 0.95);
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

double AmerStoragePremiumRater::rateBrokerageByRoute(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateDiscountByRoute(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateDiscount(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.DISCOUNT", 1.10);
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

double AmerStoragePremiumRater::rateLoadingByAge(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateExcess(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.EXCESS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePremiumRater::rateLevyForPeril(const AmerStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_PREMIUM.LEVYFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
