// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoStatementRater::EmeaCargoStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo statement");
    }
}

double EmeaCargoStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoStatementRater::baseRate(const EmeaCargoStatementInput& in) const {
    const double rate = lookup("EMEA_CARGO_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaCargoStatementRater::validate(const EmeaCargoStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaCargoStatementRater::rateReserveForTerm(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateLevyByClass(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateSurchargeByRoute(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateSurcharge(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateLoading(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.LOADING", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateCommissionByAge(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.COMMISSIONBYAGE", 0.85);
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

double EmeaCargoStatementRater::rateLoadingForPeril(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.LOADINGFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateReserveForPeril(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.RESERVEFORPERIL", 1.10);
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

double EmeaCargoStatementRater::rateDiscountByAge(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateLevy(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.LEVY", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoStatementRater::rateLevyForPeril(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.LEVYFORPERIL", 1.10);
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

double EmeaCargoStatementRater::rateDiscountByClass(const EmeaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_STATEMENT.DISCOUNTBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
