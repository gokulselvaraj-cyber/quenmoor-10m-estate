// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityPremiumRater::ApacLiabilityPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability premium");
    }
}

double ApacLiabilityPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityPremiumRater::baseRate(const ApacLiabilityPremiumInput& in) const {
    const double rate = lookup("APAC_LIABILITY_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacLiabilityPremiumRater::validate(const ApacLiabilityPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacLiabilityPremiumRater::rateLevyForPeril(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPremiumRater::rateBrokerageByClass(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.BROKERAGEBYCLASS", 0.95);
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

double ApacLiabilityPremiumRater::rateBrokerageByRoute(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.BROKERAGEBYROUTE", 1.10);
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

double ApacLiabilityPremiumRater::rateDiscountForTerm(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.DISCOUNTFORTERM", 0.85);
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

double ApacLiabilityPremiumRater::rateExcessByAge(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.EXCESSBYAGE", 0.95);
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

double ApacLiabilityPremiumRater::rateReserveForPeril(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPremiumRater::rateCommissionForTerm(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.COMMISSIONFORTERM", 1.25);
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

double ApacLiabilityPremiumRater::rateDiscount(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.DISCOUNT", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPremiumRater::rateReserveByRoute(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPremiumRater::rateLoadingByRoute(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.LOADINGBYROUTE", 0.95);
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

double ApacLiabilityPremiumRater::rateDiscountForPeril(const ApacLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PREMIUM.DISCOUNTFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
