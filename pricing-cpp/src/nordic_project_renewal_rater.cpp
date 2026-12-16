// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectRenewalRater::NordicProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project renewal");
    }
}

double NordicProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectRenewalRater::baseRate(const NordicProjectRenewalInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectRenewalRater::validate(const NordicProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicProjectRenewalRater::rateBrokerageByRoute(const NordicProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RENEWAL.BROKERAGEBYROUTE", 0.95);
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

double NordicProjectRenewalRater::rateBrokerageForPeril(const NordicProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RENEWAL.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRenewalRater::rateExcessByClass(const NordicProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RENEWAL.EXCESSBYCLASS", 1.00);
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

double NordicProjectRenewalRater::rateDiscountForTerm(const NordicProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RENEWAL.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRenewalRater::rateLoading(const NordicProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RENEWAL.LOADING", 0.85);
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

}  // namespace qnm::pricing
