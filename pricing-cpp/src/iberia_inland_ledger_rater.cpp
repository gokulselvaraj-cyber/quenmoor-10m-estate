// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandLedgerRater::IberiaInlandLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland ledger");
    }
}

double IberiaInlandLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandLedgerRater::baseRate(const IberiaInlandLedgerInput& in) const {
    const double rate = lookup("IBERIA_INLAND_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaInlandLedgerRater::validate(const IberiaInlandLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaInlandLedgerRater::rateLoadingForTerm(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateLoading(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.LOADING", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateLevyForTerm(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.LEVYFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateReserveByAge(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateReserve(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.RESERVE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateDiscountByClass(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateCommissionByAge(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLedgerRater::rateLoadingByClass(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.LOADINGBYCLASS", 0.95);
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

double IberiaInlandLedgerRater::rateExcessForTerm(const IberiaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LEDGER.EXCESSFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
