// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitCurrencyRater::IberiaTransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit currency");
    }
}

double IberiaTransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitCurrencyRater::baseRate(const IberiaTransitCurrencyInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitCurrencyRater::validate(const IberiaTransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaTransitCurrencyRater::rateBrokerageByRoute(const IberiaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CURRENCY.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCurrencyRater::rateReserveForTerm(const IberiaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CURRENCY.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCurrencyRater::rateSurchargeForPeril(const IberiaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CURRENCY.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCurrencyRater::rateSurchargeForTerm(const IberiaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CURRENCY.SURCHARGEFORTERM", 0.95);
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

double IberiaTransitCurrencyRater::rateCommission(const IberiaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CURRENCY.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
