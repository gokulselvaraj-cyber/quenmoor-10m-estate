// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerCurrencyRater::GulfBrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker currency");
    }
}

double GulfBrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerCurrencyRater::baseRate(const GulfBrokerCurrencyInput& in) const {
    const double rate = lookup("GULF_BROKER_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfBrokerCurrencyRater::validate(const GulfBrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfBrokerCurrencyRater::rateReserveForPeril(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCurrencyRater::rateExcessByRoute(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.EXCESSBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCurrencyRater::rateBrokerageByRoute(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.BROKERAGEBYROUTE", 0.95);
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

double GulfBrokerCurrencyRater::rateBrokerageForPeril(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.BROKERAGEFORPERIL", 1.25);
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

double GulfBrokerCurrencyRater::rateLevyForPeril(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.LEVYFORPERIL", 1.25);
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

double GulfBrokerCurrencyRater::rateLoadingByRoute(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCurrencyRater::rateReserveForTerm(const GulfBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CURRENCY.RESERVEFORTERM", 0.85);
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

}  // namespace qnm::pricing
