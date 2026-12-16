// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerCoverageRater::AmerBrokerCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker coverage");
    }
}

double AmerBrokerCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerCoverageRater::baseRate(const AmerBrokerCoverageInput& in) const {
    const double rate = lookup("AMER_BROKER_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerBrokerCoverageRater::validate(const AmerBrokerCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerBrokerCoverageRater::rateBrokerageForPeril(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.BROKERAGEFORPERIL", 1.00);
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

double AmerBrokerCoverageRater::rateBrokerageByRoute(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCoverageRater::rateDiscountByAge(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.DISCOUNTBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCoverageRater::rateLoadingForTerm(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.LOADINGFORTERM", 1.10);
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

double AmerBrokerCoverageRater::rateSurchargeForPeril(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCoverageRater::rateReserveForTerm(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.RESERVEFORTERM", 1.25);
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

double AmerBrokerCoverageRater::rateLoadingForPeril(const AmerBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COVERAGE.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
