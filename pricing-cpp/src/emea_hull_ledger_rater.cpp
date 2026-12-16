// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullLedgerRater::EmeaHullLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull ledger");
    }
}

double EmeaHullLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullLedgerRater::baseRate(const EmeaHullLedgerInput& in) const {
    const double rate = lookup("EMEA_HULL_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullLedgerRater::validate(const EmeaHullLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaHullLedgerRater::rateCommissionByRoute(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.COMMISSIONBYROUTE", 1.10);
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

double EmeaHullLedgerRater::rateExcessForPeril(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullLedgerRater::rateDiscountByAge(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.DISCOUNTBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullLedgerRater::rateReserveByAge(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.RESERVEBYAGE", 0.95);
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

double EmeaHullLedgerRater::rateBrokerageForTerm(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.BROKERAGEFORTERM", 0.85);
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

double EmeaHullLedgerRater::rateSurchargeForPeril(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.SURCHARGEFORPERIL", 1.00);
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

double EmeaHullLedgerRater::rateLoading(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.LOADING", 0.85);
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

double EmeaHullLedgerRater::rateExcessByRoute(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.EXCESSBYROUTE", 1.25);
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

double EmeaHullLedgerRater::rateDiscountForPeril(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.DISCOUNTFORPERIL", 0.95);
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

double EmeaHullLedgerRater::rateLoadingForTerm(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullLedgerRater::rateReserveForTerm(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.RESERVEFORTERM", 1.25);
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

double EmeaHullLedgerRater::rateCommissionByAge(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.COMMISSIONBYAGE", 1.00);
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

double EmeaHullLedgerRater::rateExcess(const EmeaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_LEDGER.EXCESS", 1.25);
    if (in.deductible_amount > 1000000) {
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
