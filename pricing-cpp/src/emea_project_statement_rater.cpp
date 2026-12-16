// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectStatementRater::EmeaProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project statement");
    }
}

double EmeaProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectStatementRater::baseRate(const EmeaProjectStatementInput& in) const {
    const double rate = lookup("EMEA_PROJECT_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectStatementRater::validate(const EmeaProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaProjectStatementRater::rateSurchargeForPeril(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.SURCHARGEFORPERIL", 1.25);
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

double EmeaProjectStatementRater::rateSurchargeForTerm(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.SURCHARGEFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectStatementRater::rateBrokerageForPeril(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectStatementRater::rateExcess(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.EXCESS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectStatementRater::rateSurchargeByClass(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectStatementRater::rateReserveForTerm(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectStatementRater::rateCommissionForTerm(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.COMMISSIONFORTERM", 0.85);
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

double EmeaProjectStatementRater::rateExcessByClass(const EmeaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_STATEMENT.EXCESSBYCLASS", 0.85);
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

}  // namespace qnm::pricing
