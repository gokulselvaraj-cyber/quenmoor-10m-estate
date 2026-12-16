// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectStatementRater::NordicProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project statement");
    }
}

double NordicProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectStatementRater::baseRate(const NordicProjectStatementInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicProjectStatementRater::validate(const NordicProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicProjectStatementRater::rateLoadingForTerm(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateExcessByAge(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateCommissionForTerm(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.COMMISSIONFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateLoading(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.LOADING", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateDiscount(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.DISCOUNT", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateSurchargeForPeril(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateBrokerageByClass(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateReserveForTerm(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.RESERVEFORTERM", 1.00);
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

double NordicProjectStatementRater::rateReserveByClass(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.RESERVEBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateReserveForPeril(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectStatementRater::rateSurcharge(const NordicProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_STATEMENT.SURCHARGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
