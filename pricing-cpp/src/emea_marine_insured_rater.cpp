// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineInsuredRater::EmeaMarineInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine insured");
    }
}

double EmeaMarineInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineInsuredRater::baseRate(const EmeaMarineInsuredInput& in) const {
    const double rate = lookup("EMEA_MARINE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineInsuredRater::validate(const EmeaMarineInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaMarineInsuredRater::rateSurcharge(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.SURCHARGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInsuredRater::rateBrokerageByAge(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInsuredRater::rateDiscountByClass(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.DISCOUNTBYCLASS", 0.95);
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

double EmeaMarineInsuredRater::rateSurchargeByAge(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.SURCHARGEBYAGE", 0.85);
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

double EmeaMarineInsuredRater::rateExcessByRoute(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.EXCESSBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInsuredRater::rateSurchargeForPeril(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.SURCHARGEFORPERIL", 1.25);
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

double EmeaMarineInsuredRater::rateExcessByAge(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.EXCESSBYAGE", 1.00);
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

double EmeaMarineInsuredRater::rateLevyByClass(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.LEVYBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInsuredRater::rateLoading(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.LOADING", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInsuredRater::rateLevyByAge(const EmeaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSURED.LEVYBYAGE", 1.10);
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

}  // namespace qnm::pricing
