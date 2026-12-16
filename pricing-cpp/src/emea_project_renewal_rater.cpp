// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectRenewalRater::EmeaProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project renewal");
    }
}

double EmeaProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectRenewalRater::baseRate(const EmeaProjectRenewalInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectRenewalRater::validate(const EmeaProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaProjectRenewalRater::rateLoadingForPeril(const EmeaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RENEWAL.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRenewalRater::rateReserve(const EmeaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RENEWAL.RESERVE", 1.25);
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

double EmeaProjectRenewalRater::rateExcessByAge(const EmeaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RENEWAL.EXCESSBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRenewalRater::rateSurcharge(const EmeaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RENEWAL.SURCHARGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRenewalRater::rateLoadingByRoute(const EmeaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RENEWAL.LOADINGBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
