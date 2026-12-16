// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoStatementRater::ApacCargoStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo statement");
    }
}

double ApacCargoStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoStatementRater::baseRate(const ApacCargoStatementInput& in) const {
    const double rate = lookup("APAC_CARGO_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacCargoStatementRater::validate(const ApacCargoStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacCargoStatementRater::rateDiscount(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.DISCOUNT", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoStatementRater::rateCommissionForPeril(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.COMMISSIONFORPERIL", 1.25);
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

double ApacCargoStatementRater::rateReserveForTerm(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.RESERVEFORTERM", 1.25);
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

double ApacCargoStatementRater::rateReserve(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.RESERVE", 1.10);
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

double ApacCargoStatementRater::rateReserveByClass(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.RESERVEBYCLASS", 1.25);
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

double ApacCargoStatementRater::rateLoadingForPeril(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoStatementRater::rateBrokerageForPeril(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.BROKERAGEFORPERIL", 1.00);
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

double ApacCargoStatementRater::rateSurchargeByClass(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.SURCHARGEBYCLASS", 1.25);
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

double ApacCargoStatementRater::rateLoadingByRoute(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.LOADINGBYROUTE", 1.10);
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

double ApacCargoStatementRater::rateExcessByClass(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.EXCESSBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoStatementRater::rateDiscountByClass(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.DISCOUNTBYCLASS", 1.10);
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

double ApacCargoStatementRater::rateLevyByRoute(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.LEVYBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoStatementRater::rateDiscountByRoute(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.DISCOUNTBYROUTE", 1.10);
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

double ApacCargoStatementRater::rateReserveByAge(const ApacCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_STATEMENT.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
