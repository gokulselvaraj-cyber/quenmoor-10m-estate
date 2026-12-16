// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerInsuredRater::BrokerInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker insured");
    }
}

double BrokerInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerInsuredRater::baseRate(const BrokerInsuredInput& in) const {
    const double rate = lookup("BROKER_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> BrokerInsuredRater::validate(const BrokerInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double BrokerInsuredRater::rateLoadingByRoute(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateDiscountForPeril(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.DISCOUNTFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateLoadingForTerm(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateLevy(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.LEVY", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateBrokerageByClass(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.BROKERAGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateDiscountByRoute(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInsuredRater::rateBrokerageByRoute(const BrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSURED.BROKERAGEBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
