// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineLedgerRater::AmerMarineLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine ledger");
    }
}

double AmerMarineLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineLedgerRater::baseRate(const AmerMarineLedgerInput& in) const {
    const double rate = lookup("AMER_MARINE_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarineLedgerRater::validate(const AmerMarineLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerMarineLedgerRater::rateLoadingByRoute(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateSurchargeByClass(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.SURCHARGEBYCLASS", 1.25);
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

double AmerMarineLedgerRater::rateDiscountByAge(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateReserveByRoute(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.RESERVEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateLoading(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.LOADING", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateLevyByAge(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.LEVYBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateCommissionForPeril(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateReserveByAge(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.RESERVEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateLevyByClass(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateDiscountByRoute(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLedgerRater::rateBrokerage(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.BROKERAGE", 0.95);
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

double AmerMarineLedgerRater::rateLevyForTerm(const AmerMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LEDGER.LEVYFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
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
