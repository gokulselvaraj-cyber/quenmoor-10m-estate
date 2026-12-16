// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectRetrocessionRater::NordicProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project retrocession");
    }
}

double NordicProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectRetrocessionRater::baseRate(const NordicProjectRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectRetrocessionRater::validate(const NordicProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicProjectRetrocessionRater::rateCommissionByRoute(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.COMMISSIONBYROUTE", 1.10);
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

double NordicProjectRetrocessionRater::rateReserveByAge(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.RESERVEBYAGE", 1.00);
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

double NordicProjectRetrocessionRater::rateReserveByRoute(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.RESERVEBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRetrocessionRater::rateExcess(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.EXCESS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRetrocessionRater::rateLevyForPeril(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRetrocessionRater::rateLevyForTerm(const NordicProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RETROCESSION.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
