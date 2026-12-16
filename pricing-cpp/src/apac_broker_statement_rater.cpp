// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerStatementRater::ApacBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker statement");
    }
}

double ApacBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerStatementRater::baseRate(const ApacBrokerStatementInput& in) const {
    const double rate = lookup("APAC_BROKER_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerStatementRater::validate(const ApacBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacBrokerStatementRater::rateReserveForPeril(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerStatementRater::rateReserveByAge(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.RESERVEBYAGE", 1.00);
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

double ApacBrokerStatementRater::rateLoadingByAge(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.LOADINGBYAGE", 1.00);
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

double ApacBrokerStatementRater::rateSurchargeByRoute(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.SURCHARGEBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerStatementRater::rateCommissionByRoute(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerStatementRater::rateLevyByRoute(const ApacBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_STATEMENT.LEVYBYROUTE", 1.25);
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
