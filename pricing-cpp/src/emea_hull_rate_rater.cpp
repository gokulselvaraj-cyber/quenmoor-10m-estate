// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullRateRater::EmeaHullRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull rate");
    }
}

double EmeaHullRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullRateRater::baseRate(const EmeaHullRateInput& in) const {
    const double rate = lookup("EMEA_HULL_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaHullRateRater::validate(const EmeaHullRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaHullRateRater::rateBrokerageForTerm(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateExcessByClass(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateSurchargeByClass(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateLevyByClass(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.LEVYBYCLASS", 1.10);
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

double EmeaHullRateRater::rateDiscountForPeril(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.DISCOUNTFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateBrokerage(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.BROKERAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateReserveByRoute(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.RESERVEBYROUTE", 1.10);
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

double EmeaHullRateRater::rateExcessByRoute(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.EXCESSBYROUTE", 1.10);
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

double EmeaHullRateRater::rateLevyByAge(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.LEVYBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateSurchargeByRoute(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateBrokerageByRoute(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRateRater::rateSurcharge(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.SURCHARGE", 1.25);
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

double EmeaHullRateRater::rateExcessForTerm(const EmeaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RATE.EXCESSFORTERM", 1.00);
    if (in.net_amount > 50000) {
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
