// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCoverageRater::NordicBrokerCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker coverage");
    }
}

double NordicBrokerCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCoverageRater::baseRate(const NordicBrokerCoverageInput& in) const {
    const double rate = lookup("NORDIC_BROKER_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicBrokerCoverageRater::validate(const NordicBrokerCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicBrokerCoverageRater::rateLoadingByRoute(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCoverageRater::rateCommissionForPeril(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCoverageRater::rateExcessByAge(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCoverageRater::rateDiscountForTerm(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.DISCOUNTFORTERM", 1.25);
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

double NordicBrokerCoverageRater::rateSurchargeByRoute(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.SURCHARGEBYROUTE", 1.00);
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

double NordicBrokerCoverageRater::rateCommissionByRoute(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCoverageRater::rateBrokerageByAge(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.BROKERAGEBYAGE", 0.95);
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

double NordicBrokerCoverageRater::rateSurchargeByAge(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.SURCHARGEBYAGE", 0.85);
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

double NordicBrokerCoverageRater::rateBrokerageForPeril(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.BROKERAGEFORPERIL", 1.25);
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

double NordicBrokerCoverageRater::rateLevyByAge(const NordicBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COVERAGE.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
