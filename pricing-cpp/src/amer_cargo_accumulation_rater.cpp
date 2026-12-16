// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoAccumulationRater::AmerCargoAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo accumulation");
    }
}

double AmerCargoAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoAccumulationRater::baseRate(const AmerCargoAccumulationInput& in) const {
    const double rate = lookup("AMER_CARGO_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerCargoAccumulationRater::validate(const AmerCargoAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerCargoAccumulationRater::rateBrokerageByAge(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.BROKERAGEBYAGE", 1.25);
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

double AmerCargoAccumulationRater::rateSurchargeByAge(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.SURCHARGEBYAGE", 1.00);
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

double AmerCargoAccumulationRater::rateBrokerageForPeril(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.BROKERAGEFORPERIL", 1.00);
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

double AmerCargoAccumulationRater::rateLevyByAge(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.LEVYBYAGE", 0.85);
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

double AmerCargoAccumulationRater::rateDiscountForPeril(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAccumulationRater::rateDiscountByClass(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAccumulationRater::rateLoadingByRoute(const AmerCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ACCUMULATION.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
