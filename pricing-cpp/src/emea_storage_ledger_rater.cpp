// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageLedgerRater::EmeaStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage ledger");
    }
}

double EmeaStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageLedgerRater::baseRate(const EmeaStorageLedgerInput& in) const {
    const double rate = lookup("EMEA_STORAGE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaStorageLedgerRater::validate(const EmeaStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaStorageLedgerRater::rateCommissionForTerm(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.COMMISSIONFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLedgerRater::rateLoadingByRoute(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.LOADINGBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLedgerRater::rateBrokerageForTerm(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.BROKERAGEFORTERM", 0.85);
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

double EmeaStorageLedgerRater::rateReserve(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.RESERVE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLedgerRater::rateDiscount(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.DISCOUNT", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLedgerRater::rateLoadingForTerm(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.LOADINGFORTERM", 0.85);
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

double EmeaStorageLedgerRater::rateExcessByAge(const EmeaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LEDGER.EXCESSBYAGE", 0.85);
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

}  // namespace qnm::pricing
