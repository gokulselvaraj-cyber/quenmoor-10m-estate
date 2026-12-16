// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerCurrencyRater::ApacBrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker currency");
    }
}

double ApacBrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerCurrencyRater::baseRate(const ApacBrokerCurrencyInput& in) const {
    const double rate = lookup("APAC_BROKER_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerCurrencyRater::validate(const ApacBrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacBrokerCurrencyRater::rateCommissionByAge(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.COMMISSIONBYAGE", 0.85);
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

double ApacBrokerCurrencyRater::rateLevyByRoute(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.LEVYBYROUTE", 1.10);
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

double ApacBrokerCurrencyRater::rateReserve(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.RESERVE", 1.10);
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

double ApacBrokerCurrencyRater::rateLoading(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.LOADING", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCurrencyRater::rateExcessByClass(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.EXCESSBYCLASS", 0.85);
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

double ApacBrokerCurrencyRater::rateLevyByClass(const ApacBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CURRENCY.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
