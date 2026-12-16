// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandStatementRater::NordicInlandStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland statement");
    }
}

double NordicInlandStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandStatementRater::baseRate(const NordicInlandStatementInput& in) const {
    const double rate = lookup("NORDIC_INLAND_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicInlandStatementRater::validate(const NordicInlandStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicInlandStatementRater::rateLoadingForPeril(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.LOADINGFORPERIL", 1.00);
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

double NordicInlandStatementRater::rateExcessByClass(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandStatementRater::rateBrokerage(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.BROKERAGE", 1.00);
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

double NordicInlandStatementRater::rateBrokerageForTerm(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.BROKERAGEFORTERM", 1.25);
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

double NordicInlandStatementRater::rateDiscountForPeril(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.DISCOUNTFORPERIL", 1.25);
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

double NordicInlandStatementRater::rateLoadingByAge(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.LOADINGBYAGE", 1.00);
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

double NordicInlandStatementRater::rateCommissionByClass(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.COMMISSIONBYCLASS", 0.85);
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

double NordicInlandStatementRater::rateReserveForTerm(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.RESERVEFORTERM", 0.85);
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

double NordicInlandStatementRater::rateReserveByClass(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.RESERVEBYCLASS", 0.95);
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

double NordicInlandStatementRater::rateDiscountByClass(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.DISCOUNTBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandStatementRater::rateSurcharge(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.SURCHARGE", 0.85);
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

double NordicInlandStatementRater::rateSurchargeByAge(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.SURCHARGEBYAGE", 1.25);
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

double NordicInlandStatementRater::rateBrokerageByClass(const NordicInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_STATEMENT.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
