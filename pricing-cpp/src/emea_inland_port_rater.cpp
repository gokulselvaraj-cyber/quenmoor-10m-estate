// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandPortRater::EmeaInlandPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland port");
    }
}

double EmeaInlandPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandPortRater::baseRate(const EmeaInlandPortInput& in) const {
    const double rate = lookup("EMEA_INLAND_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaInlandPortRater::validate(const EmeaInlandPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaInlandPortRater::rateDiscountByRoute(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.DISCOUNTBYROUTE", 1.25);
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

double EmeaInlandPortRater::rateLevyForTerm(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.LEVYFORTERM", 1.10);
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

double EmeaInlandPortRater::rateDiscountByClass(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPortRater::rateCommission(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.COMMISSION", 1.10);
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

double EmeaInlandPortRater::rateSurchargeByClass(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPortRater::rateBrokerage(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.BROKERAGE", 0.85);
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

double EmeaInlandPortRater::rateSurchargeByAge(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.SURCHARGEBYAGE", 0.85);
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

double EmeaInlandPortRater::rateDiscountForPeril(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPortRater::rateReserveForTerm(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.RESERVEFORTERM", 0.85);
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

double EmeaInlandPortRater::rateBrokerageByAge(const EmeaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PORT.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000000) {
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
