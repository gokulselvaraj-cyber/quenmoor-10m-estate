// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectStatementRater::ApacProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project statement");
    }
}

double ApacProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectStatementRater::baseRate(const ApacProjectStatementInput& in) const {
    const double rate = lookup("APAC_PROJECT_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacProjectStatementRater::validate(const ApacProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacProjectStatementRater::rateLoadingByClass(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectStatementRater::rateSurchargeForTerm(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.SURCHARGEFORTERM", 0.85);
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

double ApacProjectStatementRater::rateCommissionByAge(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.COMMISSIONBYAGE", 0.85);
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

double ApacProjectStatementRater::rateCommissionByClass(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectStatementRater::rateLoadingForPeril(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectStatementRater::rateReserve(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.RESERVE", 0.85);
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

double ApacProjectStatementRater::rateReserveForTerm(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.RESERVEFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectStatementRater::rateLevyByAge(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.LEVYBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectStatementRater::rateCommissionByRoute(const ApacProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_STATEMENT.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
