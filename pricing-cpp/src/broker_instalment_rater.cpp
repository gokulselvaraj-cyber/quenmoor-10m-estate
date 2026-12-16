// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerInstalmentRater::BrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker instalment");
    }
}

double BrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerInstalmentRater::baseRate(const BrokerInstalmentInput& in) const {
    const double rate = lookup("BROKER_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> BrokerInstalmentRater::validate(const BrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double BrokerInstalmentRater::rateSurchargeByAge(const BrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSTALMENT.SURCHARGEBYAGE", 1.00);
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

double BrokerInstalmentRater::rateReserveByAge(const BrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSTALMENT.RESERVEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInstalmentRater::rateBrokerageForTerm(const BrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSTALMENT.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInstalmentRater::rateBrokerageByClass(const BrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSTALMENT.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
