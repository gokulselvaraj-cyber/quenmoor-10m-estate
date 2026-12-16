// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerClauseRater::NordicBrokerClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker clause");
    }
}

double NordicBrokerClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerClauseRater::baseRate(const NordicBrokerClauseInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicBrokerClauseRater::validate(const NordicBrokerClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicBrokerClauseRater::rateLoadingForTerm(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClauseRater::rateReserveForPeril(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClauseRater::rateSurchargeForTerm(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.SURCHARGEFORTERM", 0.85);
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

double NordicBrokerClauseRater::rateSurchargeByClass(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.SURCHARGEBYCLASS", 1.10);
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

double NordicBrokerClauseRater::rateDiscountByRoute(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClauseRater::rateLevyByRoute(const NordicBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAUSE.LEVYBYROUTE", 1.25);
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
