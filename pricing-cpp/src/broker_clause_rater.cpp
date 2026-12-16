// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerClauseRater::BrokerClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker clause");
    }
}

double BrokerClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerClauseRater::baseRate(const BrokerClauseInput& in) const {
    const double rate = lookup("BROKER_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> BrokerClauseRater::validate(const BrokerClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double BrokerClauseRater::rateDiscountForPeril(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.DISCOUNTFORPERIL", 1.10);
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

double BrokerClauseRater::rateSurchargeByAge(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.SURCHARGEBYAGE", 0.85);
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

double BrokerClauseRater::rateExcessForPeril(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.EXCESSFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerClauseRater::rateBrokerageByRoute(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerClauseRater::rateSurcharge(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerClauseRater::rateLoadingByRoute(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.LOADINGBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerClauseRater::rateDiscountByClass(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.DISCOUNTBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerClauseRater::rateLoadingByClass(const BrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CLAUSE.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
