// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoPremiumRater::EmeaCargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo premium");
    }
}

double EmeaCargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoPremiumRater::baseRate(const EmeaCargoPremiumInput& in) const {
    const double rate = lookup("EMEA_CARGO_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaCargoPremiumRater::validate(const EmeaCargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaCargoPremiumRater::rateDiscountByClass(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.DISCOUNTBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPremiumRater::rateCommissionForTerm(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.COMMISSIONFORTERM", 0.85);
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

double EmeaCargoPremiumRater::rateSurchargeByAge(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.SURCHARGEBYAGE", 1.00);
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

double EmeaCargoPremiumRater::rateLoadingForPeril(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.LOADINGFORPERIL", 1.00);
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

double EmeaCargoPremiumRater::rateLevyByClass(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.LEVYBYCLASS", 1.25);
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

double EmeaCargoPremiumRater::rateSurchargeForPeril(const EmeaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
