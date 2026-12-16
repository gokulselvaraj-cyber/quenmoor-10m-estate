// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarinePortRater::EmeaMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine port");
    }
}

double EmeaMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarinePortRater::baseRate(const EmeaMarinePortInput& in) const {
    const double rate = lookup("EMEA_MARINE_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaMarinePortRater::validate(const EmeaMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaMarinePortRater::rateExcessForPeril(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.EXCESSFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateReserve(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.RESERVE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateDiscountByClass(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateLoadingForPeril(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.LOADINGFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateCommissionByAge(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.COMMISSIONBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateExcess(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.EXCESS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateSurchargeForPeril(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePortRater::rateCommission(const EmeaMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PORT.COMMISSION", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
