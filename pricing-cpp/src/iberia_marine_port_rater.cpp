// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarinePortRater::IberiaMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine port");
    }
}

double IberiaMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarinePortRater::baseRate(const IberiaMarinePortInput& in) const {
    const double rate = lookup("IBERIA_MARINE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarinePortRater::validate(const IberiaMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaMarinePortRater::rateDiscountByRoute(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.DISCOUNTBYROUTE", 0.95);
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

double IberiaMarinePortRater::rateLoading(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.LOADING", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePortRater::rateSurchargeByClass(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePortRater::rateDiscountForTerm(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.DISCOUNTFORTERM", 0.95);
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

double IberiaMarinePortRater::rateBrokerage(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.BROKERAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePortRater::rateBrokerageByRoute(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.BROKERAGEBYROUTE", 1.10);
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

double IberiaMarinePortRater::rateExcessByClass(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePortRater::rateDiscountByAge(const IberiaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PORT.DISCOUNTBYAGE", 0.95);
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

}  // namespace qnm::pricing
