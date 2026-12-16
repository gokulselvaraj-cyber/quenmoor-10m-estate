// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCoverageRater::IberiaCargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo coverage");
    }
}

double IberiaCargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCoverageRater::baseRate(const IberiaCargoCoverageInput& in) const {
    const double rate = lookup("IBERIA_CARGO_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaCargoCoverageRater::validate(const IberiaCargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaCargoCoverageRater::rateDiscountByClass(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateReserveByRoute(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.RESERVEBYROUTE", 0.95);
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

double IberiaCargoCoverageRater::rateLoadingForTerm(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateBrokerageForTerm(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.BROKERAGEFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateExcessForPeril(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.EXCESSFORPERIL", 1.25);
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

double IberiaCargoCoverageRater::rateLevyByAge(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.LEVYBYAGE", 1.25);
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

double IberiaCargoCoverageRater::rateBrokerageByClass(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.BROKERAGEBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateReserveByClass(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateLevyForPeril(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateReserveForPeril(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateLoadingByAge(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.LOADINGBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCoverageRater::rateCommissionByAge(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.COMMISSIONBYAGE", 1.00);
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

double IberiaCargoCoverageRater::rateExcessForTerm(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.EXCESSFORTERM", 0.85);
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

double IberiaCargoCoverageRater::rateLoading(const IberiaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COVERAGE.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
