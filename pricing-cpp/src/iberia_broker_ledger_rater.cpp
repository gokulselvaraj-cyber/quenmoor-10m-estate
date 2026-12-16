// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerLedgerRater::IberiaBrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker ledger");
    }
}

double IberiaBrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerLedgerRater::baseRate(const IberiaBrokerLedgerInput& in) const {
    const double rate = lookup("IBERIA_BROKER_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaBrokerLedgerRater::validate(const IberiaBrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaBrokerLedgerRater::rateReserveByAge(const IberiaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LEDGER.RESERVEBYAGE", 1.00);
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

double IberiaBrokerLedgerRater::rateExcessByAge(const IberiaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LEDGER.EXCESSBYAGE", 1.25);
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

double IberiaBrokerLedgerRater::rateCommissionForTerm(const IberiaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LEDGER.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerLedgerRater::rateLevyByAge(const IberiaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LEDGER.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
