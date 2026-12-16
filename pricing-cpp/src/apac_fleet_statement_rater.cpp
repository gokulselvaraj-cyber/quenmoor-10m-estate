// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetStatementRater::ApacFleetStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet statement");
    }
}

double ApacFleetStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetStatementRater::baseRate(const ApacFleetStatementInput& in) const {
    const double rate = lookup("APAC_FLEET_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacFleetStatementRater::validate(const ApacFleetStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacFleetStatementRater::rateDiscount(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.DISCOUNT", 1.25);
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

double ApacFleetStatementRater::rateLoadingForTerm(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.LOADINGFORTERM", 1.00);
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

double ApacFleetStatementRater::rateCommissionByClass(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetStatementRater::rateBrokerageByClass(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.BROKERAGEBYCLASS", 0.85);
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

double ApacFleetStatementRater::rateDiscountByClass(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetStatementRater::rateDiscountForTerm(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.DISCOUNTFORTERM", 0.95);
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

double ApacFleetStatementRater::rateExcessByClass(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.EXCESSBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetStatementRater::rateExcess(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.EXCESS", 1.25);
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

double ApacFleetStatementRater::rateReserveForPeril(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.RESERVEFORPERIL", 0.85);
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

double ApacFleetStatementRater::rateLoadingByClass(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetStatementRater::rateReserveByAge(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetStatementRater::rateSurchargeByRoute(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.SURCHARGEBYROUTE", 1.00);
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

double ApacFleetStatementRater::rateLevyByAge(const ApacFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_STATEMENT.LEVYBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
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
