// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineAccumulationRater::EmeaMarineAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine accumulation");
    }
}

double EmeaMarineAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineAccumulationRater::baseRate(const EmeaMarineAccumulationInput& in) const {
    const double rate = lookup("EMEA_MARINE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineAccumulationRater::validate(const EmeaMarineAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaMarineAccumulationRater::rateDiscountForTerm(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateReserveByAge(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.RESERVEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateReserveForTerm(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.RESERVEFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateReserveByClass(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.RESERVEBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateLevyForTerm(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.LEVYFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateCommissionByClass(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.COMMISSIONBYCLASS", 1.10);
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

double EmeaMarineAccumulationRater::rateLoadingForTerm(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.LOADINGFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateCommission(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.COMMISSION", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateReserveByRoute(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateCommissionForPeril(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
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

double EmeaMarineAccumulationRater::rateLoadingByClass(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateDiscountByClass(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.DISCOUNTBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAccumulationRater::rateLoadingForPeril(const EmeaMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ACCUMULATION.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
