// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCoverageRater::NordicCargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo coverage");
    }
}

double NordicCargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCoverageRater::baseRate(const NordicCargoCoverageInput& in) const {
    const double rate = lookup("NORDIC_CARGO_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicCargoCoverageRater::validate(const NordicCargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicCargoCoverageRater::rateLevyByClass(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.LEVYBYCLASS", 1.10);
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

double NordicCargoCoverageRater::rateDiscountByAge(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateExcessByClass(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.EXCESSBYCLASS", 1.10);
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

double NordicCargoCoverageRater::rateCommissionForTerm(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateCommissionByRoute(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.COMMISSIONBYROUTE", 0.95);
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

double NordicCargoCoverageRater::rateBrokerageForTerm(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.BROKERAGEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateBrokerage(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.BROKERAGE", 0.95);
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

double NordicCargoCoverageRater::rateDiscountByRoute(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.DISCOUNTBYROUTE", 1.10);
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

double NordicCargoCoverageRater::rateExcessForTerm(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.EXCESSFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateReserveForTerm(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateReserveByClass(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.RESERVEBYCLASS", 1.25);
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

double NordicCargoCoverageRater::rateDiscountForPeril(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCoverageRater::rateCommissionByAge(const NordicCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COVERAGE.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
