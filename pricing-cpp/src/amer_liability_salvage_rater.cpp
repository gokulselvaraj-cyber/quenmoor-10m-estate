// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilitySalvageRater::AmerLiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability salvage");
    }
}

double AmerLiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilitySalvageRater::baseRate(const AmerLiabilitySalvageInput& in) const {
    const double rate = lookup("AMER_LIABILITY_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerLiabilitySalvageRater::validate(const AmerLiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerLiabilitySalvageRater::rateCommissionByRoute(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySalvageRater::rateLoadingByRoute(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySalvageRater::rateLevy(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.LEVY", 1.25);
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

double AmerLiabilitySalvageRater::rateDiscountForPeril(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.DISCOUNTFORPERIL", 0.85);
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

double AmerLiabilitySalvageRater::rateExcessForPeril(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.EXCESSFORPERIL", 0.85);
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

double AmerLiabilitySalvageRater::rateExcess(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.EXCESS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySalvageRater::rateReserveByClass(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.RESERVEBYCLASS", 0.95);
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

double AmerLiabilitySalvageRater::rateDiscountForTerm(const AmerLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SALVAGE.DISCOUNTFORTERM", 1.10);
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

}  // namespace qnm::pricing
