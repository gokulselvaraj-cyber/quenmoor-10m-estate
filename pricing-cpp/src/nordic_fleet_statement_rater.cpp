// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetStatementRater::NordicFleetStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet statement");
    }
}

double NordicFleetStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetStatementRater::baseRate(const NordicFleetStatementInput& in) const {
    const double rate = lookup("NORDIC_FLEET_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicFleetStatementRater::validate(const NordicFleetStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicFleetStatementRater::rateBrokerageByClass(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double NordicFleetStatementRater::rateCommissionForTerm(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.COMMISSIONFORTERM", 1.10);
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

double NordicFleetStatementRater::rateDiscountForTerm(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateReserveByAge(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.RESERVEBYAGE", 0.95);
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

double NordicFleetStatementRater::rateCommissionByClass(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.COMMISSIONBYCLASS", 1.25);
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

double NordicFleetStatementRater::rateDiscountByClass(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.DISCOUNTBYCLASS", 0.85);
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

double NordicFleetStatementRater::rateLoadingForTerm(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.LOADINGFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateSurchargeForTerm(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateReserveByRoute(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.RESERVEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateDiscountForPeril(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateDiscountByRoute(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.DISCOUNTBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetStatementRater::rateLoadingForPeril(const NordicFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_STATEMENT.LOADINGFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
