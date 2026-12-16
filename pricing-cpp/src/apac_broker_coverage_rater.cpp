// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerCoverageRater::ApacBrokerCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker coverage");
    }
}

double ApacBrokerCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerCoverageRater::baseRate(const ApacBrokerCoverageInput& in) const {
    const double rate = lookup("APAC_BROKER_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacBrokerCoverageRater::validate(const ApacBrokerCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacBrokerCoverageRater::rateBrokerageForPeril(const ApacBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_COVERAGE.BROKERAGEFORPERIL", 1.10);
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

double ApacBrokerCoverageRater::rateLoadingByRoute(const ApacBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_COVERAGE.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCoverageRater::rateExcessByAge(const ApacBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_COVERAGE.EXCESSBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCoverageRater::rateCommissionByClass(const ApacBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_COVERAGE.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCoverageRater::rateDiscountByAge(const ApacBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_COVERAGE.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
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
