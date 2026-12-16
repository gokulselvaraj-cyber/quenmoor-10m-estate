// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCoverageRater::BrokerCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker coverage");
    }
}

double BrokerCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCoverageRater::baseRate(const BrokerCoverageInput& in) const {
    const double rate = lookup("BROKER_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> BrokerCoverageRater::validate(const BrokerCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double BrokerCoverageRater::rateLevyForPeril(const BrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COVERAGE.LEVYFORPERIL", 0.95);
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

double BrokerCoverageRater::rateExcessByClass(const BrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COVERAGE.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCoverageRater::rateBrokerage(const BrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COVERAGE.BROKERAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCoverageRater::rateReserveByClass(const BrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COVERAGE.RESERVEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCoverageRater::rateCommissionForTerm(const BrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COVERAGE.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
