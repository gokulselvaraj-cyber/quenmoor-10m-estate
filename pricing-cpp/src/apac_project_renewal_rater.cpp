// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectRenewalRater::ApacProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project renewal");
    }
}

double ApacProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectRenewalRater::baseRate(const ApacProjectRenewalInput& in) const {
    const double rate = lookup("APAC_PROJECT_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacProjectRenewalRater::validate(const ApacProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacProjectRenewalRater::rateReserveForTerm(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.RESERVEFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRenewalRater::rateSurchargeByRoute(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.SURCHARGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRenewalRater::rateDiscountByClass(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.DISCOUNTBYCLASS", 1.00);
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

double ApacProjectRenewalRater::rateBrokerageByClass(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRenewalRater::rateDiscountByAge(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.DISCOUNTBYAGE", 1.10);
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

double ApacProjectRenewalRater::rateReserveByClass(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.RESERVEBYCLASS", 0.95);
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

double ApacProjectRenewalRater::rateLoading(const ApacProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RENEWAL.LOADING", 1.00);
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

}  // namespace qnm::pricing
