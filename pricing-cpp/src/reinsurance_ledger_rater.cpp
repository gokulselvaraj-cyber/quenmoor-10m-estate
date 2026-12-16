// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceLedgerRater::ReinsuranceLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance ledger");
    }
}

double ReinsuranceLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceLedgerRater::baseRate(const ReinsuranceLedgerInput& in) const {
    const double rate = lookup("REINSURANCE_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ReinsuranceLedgerRater::validate(const ReinsuranceLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceLedgerRater::rateBrokerageByRoute(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.BROKERAGEBYROUTE", 1.10);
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

double ReinsuranceLedgerRater::rateReserve(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.RESERVE", 0.95);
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

double ReinsuranceLedgerRater::rateLevyByAge(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.LEVYBYAGE", 1.25);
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

double ReinsuranceLedgerRater::rateLevyForTerm(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLedgerRater::rateLoadingByClass(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLedgerRater::rateExcess(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.EXCESS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLedgerRater::rateLevyByRoute(const ReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LEDGER.LEVYBYROUTE", 1.10);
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

}  // namespace qnm::pricing
