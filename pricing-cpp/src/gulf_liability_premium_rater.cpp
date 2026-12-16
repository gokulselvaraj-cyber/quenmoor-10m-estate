// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityPremiumRater::GulfLiabilityPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability premium");
    }
}

double GulfLiabilityPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityPremiumRater::baseRate(const GulfLiabilityPremiumInput& in) const {
    const double rate = lookup("GULF_LIABILITY_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfLiabilityPremiumRater::validate(const GulfLiabilityPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfLiabilityPremiumRater::rateCommissionForTerm(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPremiumRater::rateSurcharge(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.SURCHARGE", 1.00);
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

double GulfLiabilityPremiumRater::rateCommissionForPeril(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPremiumRater::rateDiscountByAge(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.DISCOUNTBYAGE", 1.00);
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

double GulfLiabilityPremiumRater::rateReserveForPeril(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.RESERVEFORPERIL", 0.95);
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

double GulfLiabilityPremiumRater::rateSurchargeByClass(const GulfLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PREMIUM.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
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
