// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineRateRater::IberiaMarineRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine rate");
    }
}

double IberiaMarineRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineRateRater::baseRate(const IberiaMarineRateInput& in) const {
    const double rate = lookup("IBERIA_MARINE_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaMarineRateRater::validate(const IberiaMarineRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaMarineRateRater::rateLevyByAge(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.LEVYBYAGE", 1.10);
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

double IberiaMarineRateRater::rateLevyByClass(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRateRater::rateDiscountForTerm(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.DISCOUNTFORTERM", 1.10);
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

double IberiaMarineRateRater::rateSurcharge(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.SURCHARGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRateRater::rateExcessForPeril(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.EXCESSFORPERIL", 1.25);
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

double IberiaMarineRateRater::rateExcessByClass(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.EXCESSBYCLASS", 0.95);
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

double IberiaMarineRateRater::rateSurchargeByAge(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineRateRater::rateDiscount(const IberiaMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RATE.DISCOUNT", 1.10);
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
