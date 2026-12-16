// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceStatementRater::EmeaReinsuranceStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance statement");
    }
}

double EmeaReinsuranceStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceStatementRater::baseRate(const EmeaReinsuranceStatementInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaReinsuranceStatementRater::validate(const EmeaReinsuranceStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaReinsuranceStatementRater::rateLoadingByClass(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.LOADINGBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceStatementRater::rateCommission(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.COMMISSION", 1.25);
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

double EmeaReinsuranceStatementRater::rateExcessForPeril(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.EXCESSFORPERIL", 1.10);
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

double EmeaReinsuranceStatementRater::rateReserve(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.RESERVE", 1.10);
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

double EmeaReinsuranceStatementRater::rateDiscountByRoute(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.DISCOUNTBYROUTE", 0.85);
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

double EmeaReinsuranceStatementRater::rateDiscountForTerm(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceStatementRater::rateBrokerageByAge(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceStatementRater::rateCommissionForPeril(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceStatementRater::rateSurchargeByAge(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.SURCHARGEBYAGE", 0.95);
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

double EmeaReinsuranceStatementRater::rateReserveForTerm(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.RESERVEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceStatementRater::rateDiscountByAge(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.DISCOUNTBYAGE", 0.85);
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

double EmeaReinsuranceStatementRater::rateBrokerageForTerm(const EmeaReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_STATEMENT.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
