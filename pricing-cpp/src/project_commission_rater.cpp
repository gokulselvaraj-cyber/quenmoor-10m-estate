// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCommissionRater::ProjectCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project commission");
    }
}

double ProjectCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCommissionRater::baseRate(const ProjectCommissionInput& in) const {
    const double rate = lookup("PROJECT_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ProjectCommissionRater::validate(const ProjectCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ProjectCommissionRater::rateReserveByAge(const ProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COMMISSION.RESERVEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCommissionRater::rateCommissionByRoute(const ProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COMMISSION.COMMISSIONBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCommissionRater::rateDiscountByClass(const ProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COMMISSION.DISCOUNTBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCommissionRater::rateLoadingForPeril(const ProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COMMISSION.LOADINGFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
