// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCurrencyRater::NordicBrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker currency");
    }
}

double NordicBrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCurrencyRater::baseRate(const NordicBrokerCurrencyInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerCurrencyRater::validate(const NordicBrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicBrokerCurrencyRater::rateLevy(const NordicBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CURRENCY.LEVY", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCurrencyRater::rateCommissionByClass(const NordicBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CURRENCY.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCurrencyRater::rateBrokerageByRoute(const NordicBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CURRENCY.BROKERAGEBYROUTE", 1.25);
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

double NordicBrokerCurrencyRater::rateLevyByAge(const NordicBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CURRENCY.LEVYBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCurrencyRater::rateDiscount(const NordicBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CURRENCY.DISCOUNT", 1.25);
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

}  // namespace qnm::pricing
