// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityPremiumRater::AmerLiabilityPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability premium");
    }
}

double AmerLiabilityPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityPremiumRater::baseRate(const AmerLiabilityPremiumInput& in) const {
    const double rate = lookup("AMER_LIABILITY_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerLiabilityPremiumRater::validate(const AmerLiabilityPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerLiabilityPremiumRater::rateCommissionByRoute(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double AmerLiabilityPremiumRater::rateReserveByRoute(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPremiumRater::rateLoadingForTerm(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPremiumRater::rateLevy(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.LEVY", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPremiumRater::rateDiscountForPeril(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.DISCOUNTFORPERIL", 0.85);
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

double AmerLiabilityPremiumRater::rateDiscountByAge(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.DISCOUNTBYAGE", 0.95);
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

double AmerLiabilityPremiumRater::rateSurcharge(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.SURCHARGE", 1.00);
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

double AmerLiabilityPremiumRater::rateSurchargeByClass(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.SURCHARGEBYCLASS", 1.25);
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

double AmerLiabilityPremiumRater::rateCommission(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.COMMISSION", 1.25);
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

double AmerLiabilityPremiumRater::rateLoading(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.LOADING", 1.10);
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

double AmerLiabilityPremiumRater::rateLoadingByAge(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPremiumRater::rateDiscountByRoute(const AmerLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PREMIUM.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
