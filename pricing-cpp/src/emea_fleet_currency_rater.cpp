// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetCurrencyRater::EmeaFleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet currency");
    }
}

double EmeaFleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetCurrencyRater::baseRate(const EmeaFleetCurrencyInput& in) const {
    const double rate = lookup("EMEA_FLEET_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetCurrencyRater::validate(const EmeaFleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaFleetCurrencyRater::rateExcessByAge(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.EXCESSBYAGE", 1.25);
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

double EmeaFleetCurrencyRater::rateReserveByClass(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.RESERVEBYCLASS", 1.10);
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

double EmeaFleetCurrencyRater::rateBrokerageByRoute(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.BROKERAGEBYROUTE", 1.10);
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

double EmeaFleetCurrencyRater::rateSurchargeForTerm(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.SURCHARGEFORTERM", 0.95);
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

double EmeaFleetCurrencyRater::rateExcessForTerm(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.EXCESSFORTERM", 1.25);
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

double EmeaFleetCurrencyRater::rateDiscountForPeril(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCurrencyRater::rateDiscount(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.DISCOUNT", 0.95);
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

double EmeaFleetCurrencyRater::rateLevyByAge(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCurrencyRater::rateReserveForTerm(const EmeaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CURRENCY.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
