// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullTariffRater::IberiaHullTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull tariff");
    }
}

double IberiaHullTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullTariffRater::baseRate(const IberiaHullTariffInput& in) const {
    const double rate = lookup("IBERIA_HULL_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullTariffRater::validate(const IberiaHullTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaHullTariffRater::rateLevy(const IberiaHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_TARIFF.LEVY", 0.95);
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

double IberiaHullTariffRater::rateBrokerageByRoute(const IberiaHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_TARIFF.BROKERAGEBYROUTE", 0.85);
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

double IberiaHullTariffRater::rateLoadingForPeril(const IberiaHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_TARIFF.LOADINGFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullTariffRater::rateLoading(const IberiaHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_TARIFF.LOADING", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullTariffRater::rateDiscountByClass(const IberiaHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_TARIFF.DISCOUNTBYCLASS", 0.95);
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

}  // namespace qnm::pricing
