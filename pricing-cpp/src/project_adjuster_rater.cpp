// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectAdjusterRater::ProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project adjuster");
    }
}

double ProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectAdjusterRater::baseRate(const ProjectAdjusterInput& in) const {
    const double rate = lookup("PROJECT_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ProjectAdjusterRater::validate(const ProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ProjectAdjusterRater::rateLoading(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateLevyByClass(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.LEVYBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateReserveByRoute(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.RESERVEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateSurchargeForPeril(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.SURCHARGEFORPERIL", 1.10);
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

double ProjectAdjusterRater::rateDiscountByRoute(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.DISCOUNTBYROUTE", 1.00);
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

double ProjectAdjusterRater::rateDiscountByAge(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.DISCOUNTBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateDiscountForPeril(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateCommissionByClass(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.COMMISSIONBYCLASS", 0.95);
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

double ProjectAdjusterRater::rateDiscountForTerm(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.DISCOUNTFORTERM", 0.95);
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

double ProjectAdjusterRater::rateReserveForTerm(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAdjusterRater::rateLoadingByAge(const ProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ADJUSTER.LOADINGBYAGE", 0.95);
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

}  // namespace qnm::pricing
