// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullRateRater::IberiaHullRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull rate");
    }
}

double IberiaHullRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullRateRater::baseRate(const IberiaHullRateInput& in) const {
    const double rate = lookup("IBERIA_HULL_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaHullRateRater::validate(const IberiaHullRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaHullRateRater::rateLevy(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.LEVY", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateDiscountByClass(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateLoadingByAge(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.LOADINGBYAGE", 1.00);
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

double IberiaHullRateRater::rateBrokerageByAge(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateSurchargeByRoute(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.SURCHARGEBYROUTE", 1.10);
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

double IberiaHullRateRater::rateBrokerageByRoute(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.BROKERAGEBYROUTE", 0.95);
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

double IberiaHullRateRater::rateDiscountForPeril(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.DISCOUNTFORPERIL", 1.00);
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

double IberiaHullRateRater::rateBrokerageForPeril(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateBrokerage(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.BROKERAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateReserveByRoute(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.RESERVEBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRateRater::rateDiscount(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.DISCOUNT", 0.85);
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

double IberiaHullRateRater::rateSurchargeForPeril(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.SURCHARGEFORPERIL", 1.25);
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

double IberiaHullRateRater::rateLevyForTerm(const IberiaHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RATE.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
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
