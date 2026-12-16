// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineContainerRater::EmeaMarineContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine container");
    }
}

double EmeaMarineContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineContainerRater::baseRate(const EmeaMarineContainerInput& in) const {
    const double rate = lookup("EMEA_MARINE_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaMarineContainerRater::validate(const EmeaMarineContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaMarineContainerRater::rateSurchargeByRoute(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.SURCHARGEBYROUTE", 0.85);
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

double EmeaMarineContainerRater::rateLevyByAge(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateReserve(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.RESERVE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateSurcharge(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.SURCHARGE", 1.00);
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

double EmeaMarineContainerRater::rateExcess(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.EXCESS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateBrokerageByRoute(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateLoadingByRoute(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.LOADINGBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateDiscountByAge(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateSurchargeByAge(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.SURCHARGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineContainerRater::rateLevyForTerm(const EmeaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONTAINER.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
