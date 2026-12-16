// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetLedgerRater::AmerFleetLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet ledger");
    }
}

double AmerFleetLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetLedgerRater::baseRate(const AmerFleetLedgerInput& in) const {
    const double rate = lookup("AMER_FLEET_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerFleetLedgerRater::validate(const AmerFleetLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerFleetLedgerRater::rateBrokerage(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateLoadingByAge(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateDiscountByClass(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.DISCOUNTBYCLASS", 0.95);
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

double AmerFleetLedgerRater::rateLevyByRoute(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.LEVYBYROUTE", 0.95);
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

double AmerFleetLedgerRater::rateDiscountForPeril(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateCommissionByClass(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.COMMISSIONBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateSurchargeForTerm(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateReserveByAge(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.RESERVEBYAGE", 1.25);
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

double AmerFleetLedgerRater::rateSurchargeByClass(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.SURCHARGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLedgerRater::rateSurchargeByAge(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.SURCHARGEBYAGE", 1.25);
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

double AmerFleetLedgerRater::rateExcessByRoute(const AmerFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LEDGER.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
