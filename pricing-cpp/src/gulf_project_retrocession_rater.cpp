// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectRetrocessionRater::GulfProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project retrocession");
    }
}

double GulfProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectRetrocessionRater::baseRate(const GulfProjectRetrocessionInput& in) const {
    const double rate = lookup("GULF_PROJECT_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfProjectRetrocessionRater::validate(const GulfProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfProjectRetrocessionRater::rateDiscountByRoute(const GulfProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RETROCESSION.DISCOUNTBYROUTE", 0.95);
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

double GulfProjectRetrocessionRater::rateDiscountByClass(const GulfProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double GulfProjectRetrocessionRater::rateExcessByAge(const GulfProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RETROCESSION.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectRetrocessionRater::rateCommissionForTerm(const GulfProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RETROCESSION.COMMISSIONFORTERM", 1.10);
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

double GulfProjectRetrocessionRater::rateBrokerageByClass(const GulfProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_RETROCESSION.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
