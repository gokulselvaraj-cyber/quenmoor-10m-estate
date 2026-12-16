// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectStatementRater::ProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project statement");
    }
}

double ProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectStatementRater::baseRate(const ProjectStatementInput& in) const {
    const double rate = lookup("PROJECT_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectStatementRater::validate(const ProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ProjectStatementRater::rateSurchargeByRoute(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateSurchargeForPeril(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateReserveByAge(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.RESERVEBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateExcessForTerm(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.EXCESSFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateExcessForPeril(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.EXCESSFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateSurchargeForTerm(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateCommissionByRoute(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateReserveByClass(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.RESERVEBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateLoadingByRoute(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.LOADINGBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateCommissionForTerm(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateReserve(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.RESERVE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectStatementRater::rateCommissionByAge(const ProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_STATEMENT.COMMISSIONBYAGE", 0.85);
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
