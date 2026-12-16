// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCoverageRater::FleetCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet coverage");
    }
}

double FleetCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCoverageRater::baseRate(const FleetCoverageInput& in) const {
    const double rate = lookup("FLEET_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> FleetCoverageRater::validate(const FleetCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double FleetCoverageRater::rateReserveForTerm(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateLevyByAge(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.LEVYBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateExcessByRoute(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.EXCESSBYROUTE", 0.95);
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

double FleetCoverageRater::rateLoadingForTerm(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.LOADINGFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateExcessByAge(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.EXCESSBYAGE", 1.00);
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

double FleetCoverageRater::rateBrokerageByAge(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateDiscountForPeril(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.DISCOUNTFORPERIL", 0.95);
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

double FleetCoverageRater::rateExcessForPeril(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateDiscount(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.DISCOUNT", 1.10);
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

double FleetCoverageRater::rateDiscountByAge(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.DISCOUNTBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateLevyByRoute(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.LEVYBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateExcess(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.EXCESS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCoverageRater::rateReserveForPeril(const FleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_COVERAGE.RESERVEFORPERIL", 1.10);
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
