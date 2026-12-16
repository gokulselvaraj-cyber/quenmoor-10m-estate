// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshorePremiumRater::EmeaOffshorePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore premium");
    }
}

double EmeaOffshorePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshorePremiumRater::baseRate(const EmeaOffshorePremiumInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaOffshorePremiumRater::validate(const EmeaOffshorePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaOffshorePremiumRater::rateDiscountForTerm(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.DISCOUNTFORTERM", 1.00);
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

double EmeaOffshorePremiumRater::rateSurchargeByAge(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePremiumRater::rateSurchargeForTerm(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.SURCHARGEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePremiumRater::rateCommissionByAge(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.COMMISSIONBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePremiumRater::rateLevyForPeril(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.LEVYFORPERIL", 1.25);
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

double EmeaOffshorePremiumRater::rateBrokerageForPeril(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePremiumRater::rateSurchargeForPeril(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.SURCHARGEFORPERIL", 0.85);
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

double EmeaOffshorePremiumRater::rateBrokerage(const EmeaOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PREMIUM.BROKERAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
