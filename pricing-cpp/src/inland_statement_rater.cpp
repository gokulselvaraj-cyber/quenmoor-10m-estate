// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandStatementRater::InlandStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland statement");
    }
}

double InlandStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandStatementRater::baseRate(const InlandStatementInput& in) const {
    const double rate = lookup("INLAND_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandStatementRater::validate(const InlandStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double InlandStatementRater::rateLoading(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.LOADING", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandStatementRater::rateSurchargeByAge(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.SURCHARGEBYAGE", 0.95);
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

double InlandStatementRater::rateExcess(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.EXCESS", 1.10);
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

double InlandStatementRater::rateReserveForTerm(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.RESERVEFORTERM", 1.10);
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

double InlandStatementRater::rateBrokerageByClass(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.BROKERAGEBYCLASS", 1.10);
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

double InlandStatementRater::rateExcessByClass(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.EXCESSBYCLASS", 0.95);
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

double InlandStatementRater::rateExcessByRoute(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.EXCESSBYROUTE", 0.85);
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

double InlandStatementRater::rateExcessByAge(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.EXCESSBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandStatementRater::rateLevyForPeril(const InlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_STATEMENT.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
