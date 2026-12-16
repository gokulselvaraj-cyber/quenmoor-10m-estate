// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCurrencyRater::NordicHullCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull currency");
    }
}

double NordicHullCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCurrencyRater::baseRate(const NordicHullCurrencyInput& in) const {
    const double rate = lookup("NORDIC_HULL_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicHullCurrencyRater::validate(const NordicHullCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicHullCurrencyRater::rateSurchargeForPeril(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.SURCHARGEFORPERIL", 0.85);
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

double NordicHullCurrencyRater::rateLevyForPeril(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.LEVYFORPERIL", 0.95);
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

double NordicHullCurrencyRater::rateLoadingByRoute(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCurrencyRater::rateDiscountByRoute(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCurrencyRater::rateSurchargeForTerm(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.SURCHARGEFORTERM", 1.10);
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

double NordicHullCurrencyRater::rateBrokerageByClass(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCurrencyRater::rateSurchargeByClass(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.SURCHARGEBYCLASS", 1.25);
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

double NordicHullCurrencyRater::rateLoadingByAge(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCurrencyRater::rateBrokerageByAge(const NordicHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CURRENCY.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
