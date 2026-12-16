// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectAdjusterRater::ApacProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project adjuster");
    }
}

double ApacProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectAdjusterRater::baseRate(const ApacProjectAdjusterInput& in) const {
    const double rate = lookup("APAC_PROJECT_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacProjectAdjusterRater::validate(const ApacProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacProjectAdjusterRater::rateCommission(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.COMMISSION", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAdjusterRater::rateCommissionByAge(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.COMMISSIONBYAGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAdjusterRater::rateExcess(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.EXCESS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAdjusterRater::rateBrokerageForPeril(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.BROKERAGEFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAdjusterRater::rateBrokerageByAge(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.BROKERAGEBYAGE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAdjusterRater::rateDiscountByRoute(const ApacProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ADJUSTER.DISCOUNTBYROUTE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
