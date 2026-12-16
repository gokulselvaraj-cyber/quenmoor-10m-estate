// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullLedgerRater::IberiaHullLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull ledger");
    }
}

double IberiaHullLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullLedgerRater::baseRate(const IberiaHullLedgerInput& in) const {
    const double rate = lookup("IBERIA_HULL_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaHullLedgerRater::validate(const IberiaHullLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaHullLedgerRater::rateSurchargeByClass(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.SURCHARGEBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateDiscountForTerm(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateCommissionByAge(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateLoadingByRoute(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateLevyByRoute(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.LEVYBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateLoading(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.LOADING", 1.10);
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

double IberiaHullLedgerRater::rateReserveByClass(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.RESERVEBYCLASS", 1.10);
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

double IberiaHullLedgerRater::rateReserve(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.RESERVE", 0.95);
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

double IberiaHullLedgerRater::rateCommission(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.COMMISSION", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateDiscountForPeril(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.DISCOUNTFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateExcessByClass(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.EXCESSBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateLoadingByAge(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateDiscountByAge(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLedgerRater::rateLevy(const IberiaHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LEDGER.LEVY", 0.95);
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

}  // namespace qnm::pricing
