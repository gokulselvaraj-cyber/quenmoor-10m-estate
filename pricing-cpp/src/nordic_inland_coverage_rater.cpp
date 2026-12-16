// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandCoverageRater::NordicInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland coverage");
    }
}

double NordicInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandCoverageRater::baseRate(const NordicInlandCoverageInput& in) const {
    const double rate = lookup("NORDIC_INLAND_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicInlandCoverageRater::validate(const NordicInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicInlandCoverageRater::rateReserveForTerm(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.RESERVEFORTERM", 1.00);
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

double NordicInlandCoverageRater::rateBrokerage(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.BROKERAGE", 1.25);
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

double NordicInlandCoverageRater::rateBrokerageForTerm(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.BROKERAGEFORTERM", 1.25);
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

double NordicInlandCoverageRater::rateDiscountByRoute(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCoverageRater::rateDiscountByClass(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.DISCOUNTBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCoverageRater::rateReserve(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.RESERVE", 1.25);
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

double NordicInlandCoverageRater::rateBrokerageByClass(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCoverageRater::rateBrokerageForPeril(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.BROKERAGEFORPERIL", 0.95);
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

double NordicInlandCoverageRater::rateReserveByAge(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.RESERVEBYAGE", 1.10);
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

double NordicInlandCoverageRater::rateLevyByAge(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.LEVYBYAGE", 1.10);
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

double NordicInlandCoverageRater::rateCommissionForTerm(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.COMMISSIONFORTERM", 0.85);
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

double NordicInlandCoverageRater::rateLoadingForPeril(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.LOADINGFORPERIL", 0.95);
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

double NordicInlandCoverageRater::rateCommission(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.COMMISSION", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCoverageRater::rateCommissionForPeril(const NordicInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COVERAGE.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
