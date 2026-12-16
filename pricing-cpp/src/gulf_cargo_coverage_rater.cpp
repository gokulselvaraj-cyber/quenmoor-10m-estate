// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoCoverageRater::GulfCargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo coverage");
    }
}

double GulfCargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoCoverageRater::baseRate(const GulfCargoCoverageInput& in) const {
    const double rate = lookup("GULF_CARGO_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfCargoCoverageRater::validate(const GulfCargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfCargoCoverageRater::rateDiscountForTerm(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.DISCOUNTFORTERM", 1.25);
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

double GulfCargoCoverageRater::rateReserveForPeril(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.RESERVEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCoverageRater::rateExcessByAge(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.EXCESSBYAGE", 1.00);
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

double GulfCargoCoverageRater::rateLoadingByClass(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.LOADINGBYCLASS", 1.10);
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

double GulfCargoCoverageRater::rateBrokerageByAge(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCoverageRater::rateLoadingForPeril(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.LOADINGFORPERIL", 0.85);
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

double GulfCargoCoverageRater::rateBrokerage(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.BROKERAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCoverageRater::rateSurchargeByRoute(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.SURCHARGEBYROUTE", 0.95);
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

double GulfCargoCoverageRater::rateDiscountByAge(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.DISCOUNTBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCoverageRater::rateBrokerageByRoute(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCoverageRater::rateDiscountByClass(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.DISCOUNTBYCLASS", 1.00);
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

double GulfCargoCoverageRater::rateLoadingForTerm(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.LOADINGFORTERM", 1.00);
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

double GulfCargoCoverageRater::rateExcess(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.EXCESS", 1.00);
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

double GulfCargoCoverageRater::rateLevyForPeril(const GulfCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COVERAGE.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
