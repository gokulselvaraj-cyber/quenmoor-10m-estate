// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandPremiumRater::InlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland premium");
    }
}

double InlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandPremiumRater::baseRate(const InlandPremiumInput& in) const {
    const double rate = lookup("INLAND_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandPremiumRater::validate(const InlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double InlandPremiumRater::rateBrokerage(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.BROKERAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPremiumRater::rateSurchargeByAge(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.SURCHARGEBYAGE", 1.10);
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

double InlandPremiumRater::rateReserveForTerm(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.RESERVEFORTERM", 0.85);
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

double InlandPremiumRater::rateSurchargeByRoute(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.SURCHARGEBYROUTE", 0.85);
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

double InlandPremiumRater::rateDiscountByClass(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.DISCOUNTBYCLASS", 0.85);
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

double InlandPremiumRater::rateLevyForPeril(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.LEVYFORPERIL", 1.10);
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

double InlandPremiumRater::rateExcessForTerm(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPremiumRater::rateReserve(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.RESERVE", 1.00);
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

double InlandPremiumRater::rateLoadingByAge(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPremiumRater::rateCommissionForPeril(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPremiumRater::rateCommissionByRoute(const InlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PREMIUM.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
