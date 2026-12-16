// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceStatementRater::ReinsuranceStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance statement");
    }
}

double ReinsuranceStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceStatementRater::baseRate(const ReinsuranceStatementInput& in) const {
    const double rate = lookup("REINSURANCE_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ReinsuranceStatementRater::validate(const ReinsuranceStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceStatementRater::rateDiscountByAge(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.DISCOUNTBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateExcessByClass(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateReserveByClass(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.RESERVEBYCLASS", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateLevyForPeril(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.LEVYFORPERIL", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateExcessForPeril(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.EXCESSFORPERIL", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateLoadingByRoute(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.LOADINGBYROUTE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateReserveByRoute(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.RESERVEBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateExcessByRoute(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.EXCESSBYROUTE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateDiscount(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.DISCOUNT", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateDiscountByClass(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.DISCOUNTBYCLASS", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateBrokerageForTerm(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.BROKERAGEFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceStatementRater::rateDiscountForPeril(const ReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_STATEMENT.DISCOUNTFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
