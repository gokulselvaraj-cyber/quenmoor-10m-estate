// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandStatementRater::ApacInlandStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland statement");
    }
}

double ApacInlandStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandStatementRater::baseRate(const ApacInlandStatementInput& in) const {
    const double rate = lookup("APAC_INLAND_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacInlandStatementRater::validate(const ApacInlandStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacInlandStatementRater::rateReserveByRoute(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.RESERVEBYROUTE", 0.85);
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

double ApacInlandStatementRater::rateSurchargeByClass(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.SURCHARGEBYCLASS", 1.10);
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

double ApacInlandStatementRater::rateLoadingForTerm(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.LOADINGFORTERM", 0.85);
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

double ApacInlandStatementRater::rateReserveByAge(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.RESERVEBYAGE", 0.95);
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

double ApacInlandStatementRater::rateLevyByRoute(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.LEVYBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandStatementRater::rateBrokerage(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.BROKERAGE", 0.85);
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

double ApacInlandStatementRater::rateLoading(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.LOADING", 1.25);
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

double ApacInlandStatementRater::rateReserve(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.RESERVE", 0.85);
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

double ApacInlandStatementRater::rateLoadingByClass(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.LOADINGBYCLASS", 0.85);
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

double ApacInlandStatementRater::rateLevyByClass(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.LEVYBYCLASS", 0.95);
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

double ApacInlandStatementRater::rateSurchargeByRoute(const ApacInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_STATEMENT.SURCHARGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
