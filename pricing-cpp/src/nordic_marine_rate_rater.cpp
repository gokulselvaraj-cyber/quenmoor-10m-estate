// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineRateRater::NordicMarineRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine rate");
    }
}

double NordicMarineRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineRateRater::baseRate(const NordicMarineRateInput& in) const {
    const double rate = lookup("NORDIC_MARINE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicMarineRateRater::validate(const NordicMarineRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicMarineRateRater::rateExcessByAge(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.EXCESSBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRateRater::rateDiscountForPeril(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRateRater::rateDiscountByClass(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRateRater::rateLevyByAge(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.LEVYBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRateRater::rateExcessForTerm(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.EXCESSFORTERM", 1.10);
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

double NordicMarineRateRater::rateBrokerageByClass(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRateRater::rateBrokerageForTerm(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.BROKERAGEFORTERM", 0.85);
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

double NordicMarineRateRater::rateExcessForPeril(const NordicMarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RATE.EXCESSFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
