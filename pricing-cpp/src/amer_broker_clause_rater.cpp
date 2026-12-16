// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerClauseRater::AmerBrokerClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker clause");
    }
}

double AmerBrokerClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerClauseRater::baseRate(const AmerBrokerClauseInput& in) const {
    const double rate = lookup("AMER_BROKER_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerBrokerClauseRater::validate(const AmerBrokerClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerBrokerClauseRater::rateSurchargeByRoute(const AmerBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAUSE.SURCHARGEBYROUTE", 1.25);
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

double AmerBrokerClauseRater::rateBrokerageByClass(const AmerBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAUSE.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerClauseRater::rateLoadingByRoute(const AmerBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAUSE.LOADINGBYROUTE", 1.10);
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

double AmerBrokerClauseRater::rateDiscount(const AmerBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAUSE.DISCOUNT", 1.25);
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

double AmerBrokerClauseRater::rateDiscountForPeril(const AmerBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAUSE.DISCOUNTFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
