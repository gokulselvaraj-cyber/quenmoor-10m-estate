// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoLedgerRater::ApacCargoLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo ledger");
    }
}

double ApacCargoLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoLedgerRater::baseRate(const ApacCargoLedgerInput& in) const {
    const double rate = lookup("APAC_CARGO_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoLedgerRater::validate(const ApacCargoLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacCargoLedgerRater::rateLoadingForPeril(const ApacCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LEDGER.LOADINGFORPERIL", 0.95);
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

double ApacCargoLedgerRater::rateReserveByClass(const ApacCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LEDGER.RESERVEBYCLASS", 0.85);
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

double ApacCargoLedgerRater::rateExcessByRoute(const ApacCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LEDGER.EXCESSBYROUTE", 1.10);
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

double ApacCargoLedgerRater::rateLoading(const ApacCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LEDGER.LOADING", 1.25);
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

double ApacCargoLedgerRater::rateSurchargeForTerm(const ApacCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LEDGER.SURCHARGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
