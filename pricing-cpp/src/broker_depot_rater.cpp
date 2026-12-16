// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerDepotRater::BrokerDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker depot");
    }
}

double BrokerDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerDepotRater::baseRate(const BrokerDepotInput& in) const {
    const double rate = lookup("BROKER_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> BrokerDepotRater::validate(const BrokerDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double BrokerDepotRater::rateLevyForPeril(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.LEVYFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDepotRater::rateReserveForTerm(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDepotRater::rateReserveByClass(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDepotRater::rateLevyByClass(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.LEVYBYCLASS", 0.85);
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

double BrokerDepotRater::rateSurchargeByAge(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.SURCHARGEBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDepotRater::rateReserveForPeril(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDepotRater::rateExcessForTerm(const BrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEPOT.EXCESSFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
