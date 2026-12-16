// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityPremiumRater::NordicLiabilityPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability premium");
    }
}

double NordicLiabilityPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityPremiumRater::baseRate(const NordicLiabilityPremiumInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityPremiumRater::validate(const NordicLiabilityPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicLiabilityPremiumRater::rateCommissionForPeril(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.COMMISSIONFORPERIL", 1.10);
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

double NordicLiabilityPremiumRater::rateReserveForPeril(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.RESERVEFORPERIL", 1.00);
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

double NordicLiabilityPremiumRater::rateReserveByClass(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.RESERVEBYCLASS", 1.10);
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

double NordicLiabilityPremiumRater::rateBrokerageByRoute(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.BROKERAGEBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateDiscountByClass(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateSurchargeForTerm(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateSurchargeForPeril(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.SURCHARGEFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateLoadingForTerm(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.LOADINGFORTERM", 1.25);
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

double NordicLiabilityPremiumRater::rateExcessForTerm(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.EXCESSFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateCommissionByRoute(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double NordicLiabilityPremiumRater::rateCommissionForTerm(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.COMMISSIONFORTERM", 1.25);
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

double NordicLiabilityPremiumRater::rateCommissionByClass(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateLevy(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.LEVY", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPremiumRater::rateCommissionByAge(const NordicLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PREMIUM.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
