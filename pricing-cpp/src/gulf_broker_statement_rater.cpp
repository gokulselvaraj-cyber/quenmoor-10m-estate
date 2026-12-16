// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerStatementRater::GulfBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker statement");
    }
}

double GulfBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerStatementRater::baseRate(const GulfBrokerStatementInput& in) const {
    const double rate = lookup("GULF_BROKER_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerStatementRater::validate(const GulfBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfBrokerStatementRater::rateLoadingByRoute(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LOADINGBYROUTE", 1.00);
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

double GulfBrokerStatementRater::rateLoadingByClass(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LOADINGBYCLASS", 0.95);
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

double GulfBrokerStatementRater::rateExcessForPeril(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.EXCESSFORPERIL", 1.10);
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

double GulfBrokerStatementRater::rateLevyForTerm(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LEVYFORTERM", 1.10);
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

double GulfBrokerStatementRater::rateBrokerage(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.BROKERAGE", 0.95);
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

double GulfBrokerStatementRater::rateDiscountByAge(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerStatementRater::rateCommissionByRoute(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.COMMISSIONBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerStatementRater::rateLevyByRoute(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LEVYBYROUTE", 1.25);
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

double GulfBrokerStatementRater::rateLevyByClass(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerStatementRater::rateLoadingForPeril(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerStatementRater::rateSurcharge(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.SURCHARGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerStatementRater::rateExcessByClass(const GulfBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_STATEMENT.EXCESSBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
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
