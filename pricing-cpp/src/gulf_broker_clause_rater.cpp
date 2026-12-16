// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerClauseRater::GulfBrokerClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker clause");
    }
}

double GulfBrokerClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerClauseRater::baseRate(const GulfBrokerClauseInput& in) const {
    const double rate = lookup("GULF_BROKER_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerClauseRater::validate(const GulfBrokerClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfBrokerClauseRater::rateCommissionByRoute(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerClauseRater::rateSurchargeByAge(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.SURCHARGEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerClauseRater::rateBrokerage(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.BROKERAGE", 1.00);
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

double GulfBrokerClauseRater::rateExcessForTerm(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.EXCESSFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerClauseRater::rateDiscountByClass(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerClauseRater::rateSurchargeForTerm(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.SURCHARGEFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerClauseRater::rateCommission(const GulfBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CLAUSE.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
