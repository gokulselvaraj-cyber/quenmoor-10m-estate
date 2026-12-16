// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectRetrocessionRater::ProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project retrocession");
    }
}

double ProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectRetrocessionRater::baseRate(const ProjectRetrocessionInput& in) const {
    const double rate = lookup("PROJECT_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ProjectRetrocessionRater::validate(const ProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ProjectRetrocessionRater::rateDiscountByAge(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.DISCOUNTBYAGE", 0.85);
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

double ProjectRetrocessionRater::rateLevyForTerm(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.LEVYFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRetrocessionRater::rateLoading(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.LOADING", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRetrocessionRater::rateExcessForPeril(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.EXCESSFORPERIL", 1.00);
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

double ProjectRetrocessionRater::rateLevy(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.LEVY", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRetrocessionRater::rateExcessForTerm(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.EXCESSFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRetrocessionRater::rateBrokerage(const ProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RETROCESSION.BROKERAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
