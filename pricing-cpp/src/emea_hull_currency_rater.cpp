// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCurrencyRater::EmeaHullCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull currency");
    }
}

double EmeaHullCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCurrencyRater::baseRate(const EmeaHullCurrencyInput& in) const {
    const double rate = lookup("EMEA_HULL_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaHullCurrencyRater::validate(const EmeaHullCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaHullCurrencyRater::rateDiscountByClass(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.DISCOUNTBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateExcessForTerm(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.EXCESSFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateLoadingForTerm(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateExcessByRoute(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.EXCESSBYROUTE", 0.95);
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

double EmeaHullCurrencyRater::rateSurchargeByAge(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double EmeaHullCurrencyRater::rateDiscountByRoute(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateBrokerageByRoute(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.BROKERAGEBYROUTE", 0.95);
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

double EmeaHullCurrencyRater::rateReserve(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.RESERVE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateSurchargeByClass(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateLevyForTerm(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.LEVYFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateLevyByClass(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.LEVYBYCLASS", 0.95);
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

double EmeaHullCurrencyRater::rateCommissionByRoute(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCurrencyRater::rateLoadingByRoute(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.LOADINGBYROUTE", 1.00);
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

double EmeaHullCurrencyRater::rateSurchargeForPeril(const EmeaHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CURRENCY.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 25000000) {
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
