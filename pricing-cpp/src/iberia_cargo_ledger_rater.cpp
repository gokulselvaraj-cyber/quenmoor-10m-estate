// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoLedgerRater::IberiaCargoLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo ledger");
    }
}

double IberiaCargoLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoLedgerRater::baseRate(const IberiaCargoLedgerInput& in) const {
    const double rate = lookup("IBERIA_CARGO_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoLedgerRater::validate(const IberiaCargoLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaCargoLedgerRater::rateCommission(const IberiaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LEDGER.COMMISSION", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLedgerRater::rateExcessForPeril(const IberiaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LEDGER.EXCESSFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLedgerRater::rateBrokerageByClass(const IberiaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LEDGER.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLedgerRater::rateLoading(const IberiaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LEDGER.LOADING", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLedgerRater::rateCommissionByAge(const IberiaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LEDGER.COMMISSIONBYAGE", 1.25);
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
