// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageLedgerRater::IberiaStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage ledger");
    }
}

double IberiaStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageLedgerRater::baseRate(const IberiaStorageLedgerInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageLedgerRater::validate(const IberiaStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaStorageLedgerRater::rateCommission(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.COMMISSION", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateReserveByRoute(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateBrokerageByAge(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.BROKERAGEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateDiscountByClass(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateCommissionByRoute(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateLevyForPeril(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateLevyForTerm(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateDiscountForPeril(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.DISCOUNTFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateDiscountByRoute(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLedgerRater::rateCommissionByAge(const IberiaStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LEDGER.COMMISSIONBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
