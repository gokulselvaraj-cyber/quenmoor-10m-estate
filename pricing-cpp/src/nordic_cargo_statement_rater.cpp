// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoStatementRater::NordicCargoStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo statement");
    }
}

double NordicCargoStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoStatementRater::baseRate(const NordicCargoStatementInput& in) const {
    const double rate = lookup("NORDIC_CARGO_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicCargoStatementRater::validate(const NordicCargoStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicCargoStatementRater::rateBrokerageForPeril(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.BROKERAGEFORPERIL", 1.10);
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

double NordicCargoStatementRater::rateLoadingForPeril(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoStatementRater::rateCommissionByClass(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.COMMISSIONBYCLASS", 0.85);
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

double NordicCargoStatementRater::rateLevyForPeril(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.LEVYFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoStatementRater::rateReserve(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.RESERVE", 1.25);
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

double NordicCargoStatementRater::rateReserveForPeril(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.RESERVEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoStatementRater::rateSurchargeForPeril(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoStatementRater::rateReserveForTerm(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.RESERVEFORTERM", 0.85);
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

double NordicCargoStatementRater::rateDiscountByRoute(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.DISCOUNTBYROUTE", 0.95);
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

double NordicCargoStatementRater::rateReserveByAge(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.RESERVEBYAGE", 0.95);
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

double NordicCargoStatementRater::rateLevyForTerm(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.LEVYFORTERM", 1.00);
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

double NordicCargoStatementRater::rateExcess(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.EXCESS", 0.85);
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

double NordicCargoStatementRater::rateCommission(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.COMMISSION", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoStatementRater::rateLoading(const NordicCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_STATEMENT.LOADING", 1.00);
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

}  // namespace qnm::pricing
