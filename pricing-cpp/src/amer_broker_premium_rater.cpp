// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerPremiumRater::AmerBrokerPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker premium");
    }
}

double AmerBrokerPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerPremiumRater::baseRate(const AmerBrokerPremiumInput& in) const {
    const double rate = lookup("AMER_BROKER_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerBrokerPremiumRater::validate(const AmerBrokerPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerBrokerPremiumRater::rateDiscountByClass(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.DISCOUNTBYCLASS", 1.25);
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

double AmerBrokerPremiumRater::rateCommissionByAge(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.COMMISSIONBYAGE", 0.95);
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

double AmerBrokerPremiumRater::rateBrokerageForTerm(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.BROKERAGEFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPremiumRater::rateLoading(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.LOADING", 1.10);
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

double AmerBrokerPremiumRater::rateExcessForTerm(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.EXCESSFORTERM", 0.85);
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

double AmerBrokerPremiumRater::rateSurchargeByAge(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPremiumRater::rateExcessForPeril(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPremiumRater::rateLoadingByClass(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.LOADINGBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPremiumRater::rateReserve(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.RESERVE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPremiumRater::rateCommissionByClass(const AmerBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PREMIUM.COMMISSIONBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
