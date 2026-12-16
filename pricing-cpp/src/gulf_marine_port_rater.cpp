// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarinePortRater::GulfMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine port");
    }
}

double GulfMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarinePortRater::baseRate(const GulfMarinePortInput& in) const {
    const double rate = lookup("GULF_MARINE_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfMarinePortRater::validate(const GulfMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfMarinePortRater::rateDiscount(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.DISCOUNT", 0.95);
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

double GulfMarinePortRater::rateLoadingForTerm(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.LOADINGFORTERM", 1.00);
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

double GulfMarinePortRater::rateCommissionForPeril(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.COMMISSIONFORPERIL", 1.25);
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

double GulfMarinePortRater::rateExcessByRoute(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePortRater::rateBrokerage(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.BROKERAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePortRater::rateBrokerageByRoute(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.BROKERAGEBYROUTE", 1.10);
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

double GulfMarinePortRater::rateLoadingByAge(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePortRater::rateDiscountForTerm(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.DISCOUNTFORTERM", 1.00);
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

double GulfMarinePortRater::rateLevyForTerm(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.LEVYFORTERM", 1.25);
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

double GulfMarinePortRater::rateReserveForPeril(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.RESERVEFORPERIL", 0.85);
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

double GulfMarinePortRater::rateLoading(const GulfMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PORT.LOADING", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
