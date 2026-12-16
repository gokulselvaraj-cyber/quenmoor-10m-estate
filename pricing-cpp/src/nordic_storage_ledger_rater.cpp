// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageLedgerRater::NordicStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage ledger");
    }
}

double NordicStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageLedgerRater::baseRate(const NordicStorageLedgerInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStorageLedgerRater::validate(const NordicStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicStorageLedgerRater::rateLoadingByAge(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLedgerRater::rateExcessForPeril(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLedgerRater::rateLevy(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.LEVY", 1.25);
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

double NordicStorageLedgerRater::rateReserveByRoute(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.RESERVEBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLedgerRater::rateLevyForPeril(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.LEVYFORPERIL", 0.95);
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

double NordicStorageLedgerRater::rateSurchargeForTerm(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.SURCHARGEFORTERM", 0.95);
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

double NordicStorageLedgerRater::rateDiscount(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.DISCOUNT", 1.00);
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

double NordicStorageLedgerRater::rateCommissionByRoute(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLedgerRater::rateBrokerage(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.BROKERAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLedgerRater::rateLevyByRoute(const NordicStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LEDGER.LEVYBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
