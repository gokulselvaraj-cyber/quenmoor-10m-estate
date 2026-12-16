// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineAccumulationRater::MarineAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine accumulation");
    }
}

double MarineAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineAccumulationRater::baseRate(const MarineAccumulationInput& in) const {
    const double rate = lookup("MARINE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> MarineAccumulationRater::validate(const MarineAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double MarineAccumulationRater::rateSurchargeByClass(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAccumulationRater::rateDiscountForPeril(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.DISCOUNTFORPERIL", 0.85);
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

double MarineAccumulationRater::rateBrokerage(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.BROKERAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAccumulationRater::rateLevyByAge(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.LEVYBYAGE", 1.10);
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

double MarineAccumulationRater::rateReserveByRoute(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.RESERVEBYROUTE", 1.25);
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

double MarineAccumulationRater::rateLevyByRoute(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.LEVYBYROUTE", 1.10);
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

double MarineAccumulationRater::rateSurchargeForPeril(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.SURCHARGEFORPERIL", 0.85);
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

double MarineAccumulationRater::rateDiscountForTerm(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.DISCOUNTFORTERM", 0.85);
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

double MarineAccumulationRater::rateDiscountByRoute(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.DISCOUNTBYROUTE", 1.25);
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

double MarineAccumulationRater::rateCommissionByRoute(const MarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ACCUMULATION.COMMISSIONBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
