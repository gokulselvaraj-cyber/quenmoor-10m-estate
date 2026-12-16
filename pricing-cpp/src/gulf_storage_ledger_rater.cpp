// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageLedgerRater::GulfStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage ledger");
    }
}

double GulfStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageLedgerRater::baseRate(const GulfStorageLedgerInput& in) const {
    const double rate = lookup("GULF_STORAGE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfStorageLedgerRater::validate(const GulfStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfStorageLedgerRater::rateBrokerage(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.BROKERAGE", 1.25);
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

double GulfStorageLedgerRater::rateLevyByRoute(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.LEVYBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLedgerRater::rateExcessByAge(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.EXCESSBYAGE", 0.95);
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

double GulfStorageLedgerRater::rateSurcharge(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.SURCHARGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLedgerRater::rateLevyByAge(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLedgerRater::rateBrokerageByClass(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLedgerRater::rateExcessByRoute(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.EXCESSBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLedgerRater::rateExcessForTerm(const GulfStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LEDGER.EXCESSFORTERM", 1.25);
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

}  // namespace qnm::pricing
