// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerLedgerRater::BrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker ledger");
    }
}

double BrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerLedgerRater::baseRate(const BrokerLedgerInput& in) const {
    const double rate = lookup("BROKER_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> BrokerLedgerRater::validate(const BrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double BrokerLedgerRater::rateBrokerage(const BrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LEDGER.BROKERAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLedgerRater::rateLoadingForTerm(const BrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LEDGER.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLedgerRater::rateReserveByAge(const BrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LEDGER.RESERVEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLedgerRater::rateLevyForPeril(const BrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LEDGER.LEVYFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLedgerRater::rateLoadingByClass(const BrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LEDGER.LOADINGBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
