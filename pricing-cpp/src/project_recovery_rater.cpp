// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectRecoveryRater::ProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project recovery");
    }
}

double ProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectRecoveryRater::baseRate(const ProjectRecoveryInput& in) const {
    const double rate = lookup("PROJECT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ProjectRecoveryRater::validate(const ProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ProjectRecoveryRater::rateDiscount(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.DISCOUNT", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRecoveryRater::rateBrokerageByClass(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.BROKERAGEBYCLASS", 0.85);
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

double ProjectRecoveryRater::rateLoadingByRoute(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.LOADINGBYROUTE", 1.10);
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

double ProjectRecoveryRater::rateSurchargeByClass(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.SURCHARGEBYCLASS", 1.00);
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

double ProjectRecoveryRater::rateLevyForPeril(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.LEVYFORPERIL", 1.00);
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

double ProjectRecoveryRater::rateLoadingForTerm(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.LOADINGFORTERM", 1.00);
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

double ProjectRecoveryRater::rateBrokerage(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.BROKERAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRecoveryRater::rateReserve(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.RESERVE", 0.95);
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

double ProjectRecoveryRater::rateReserveByAge(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.RESERVEBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRecoveryRater::rateLoadingByAge(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.LOADINGBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRecoveryRater::rateCommissionForPeril(const ProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECOVERY.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
