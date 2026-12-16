// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoLedgerRater::CargoLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo ledger");
    }
}

double CargoLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoLedgerRater::baseRate(const CargoLedgerInput& in) const {
    const double rate = lookup("CARGO_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> CargoLedgerRater::validate(const CargoLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double CargoLedgerRater::rateLoadingByRoute(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateExcessByRoute(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateSurchargeByClass(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.SURCHARGEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateDiscount(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.DISCOUNT", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateLevyByClass(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.LEVYBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateBrokerageForPeril(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLedgerRater::rateLevyByAge(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.LEVYBYAGE", 1.25);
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

double CargoLedgerRater::rateExcessForTerm(const CargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LEDGER.EXCESSFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
