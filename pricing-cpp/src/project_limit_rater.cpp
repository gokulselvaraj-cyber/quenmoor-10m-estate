// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectLimitRater::ProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project limit");
    }
}

double ProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectLimitRater::baseRate(const ProjectLimitInput& in) const {
    const double rate = lookup("PROJECT_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectLimitRater::validate(const ProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ProjectLimitRater::rateReserveByAge(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.RESERVEBYAGE", 1.25);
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

double ProjectLimitRater::rateLoadingForTerm(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.LOADINGFORTERM", 0.85);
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

double ProjectLimitRater::rateCommissionByAge(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.COMMISSIONBYAGE", 1.25);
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

double ProjectLimitRater::rateExcessForPeril(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLimitRater::rateSurchargeByRoute(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.SURCHARGEBYROUTE", 1.00);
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

double ProjectLimitRater::rateCommission(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.COMMISSION", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLimitRater::rateLevyForPeril(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.LEVYFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLimitRater::rateReserveByClass(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.RESERVEBYCLASS", 1.00);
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

double ProjectLimitRater::rateCommissionByRoute(const ProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LIMIT.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
