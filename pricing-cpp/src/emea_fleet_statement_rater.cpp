// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetStatementRater::EmeaFleetStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet statement");
    }
}

double EmeaFleetStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetStatementRater::baseRate(const EmeaFleetStatementInput& in) const {
    const double rate = lookup("EMEA_FLEET_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaFleetStatementRater::validate(const EmeaFleetStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaFleetStatementRater::rateSurchargeByClass(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetStatementRater::rateReserveForTerm(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.RESERVEFORTERM", 1.00);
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

double EmeaFleetStatementRater::rateLoading(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.LOADING", 1.10);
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

double EmeaFleetStatementRater::rateExcessForPeril(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetStatementRater::rateLevyForPeril(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.LEVYFORPERIL", 1.00);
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

double EmeaFleetStatementRater::rateSurchargeForTerm(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetStatementRater::rateReserveByAge(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.RESERVEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetStatementRater::rateCommissionForTerm(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.COMMISSIONFORTERM", 1.25);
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

double EmeaFleetStatementRater::rateReserveForPeril(const EmeaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_STATEMENT.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
