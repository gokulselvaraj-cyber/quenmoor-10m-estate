// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoClauseRater::ApacCargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo clause");
    }
}

double ApacCargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoClauseRater::baseRate(const ApacCargoClauseInput& in) const {
    const double rate = lookup("APAC_CARGO_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacCargoClauseRater::validate(const ApacCargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacCargoClauseRater::rateExcessForPeril(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.EXCESSFORPERIL", 1.10);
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

double ApacCargoClauseRater::rateLevyByClass(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.LEVYBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateDiscountByRoute(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateLoadingByClass(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.LOADINGBYCLASS", 1.00);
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

double ApacCargoClauseRater::rateBrokerageForPeril(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateLoadingByRoute(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.LOADINGBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateReserveByClass(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.RESERVEBYCLASS", 1.00);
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

double ApacCargoClauseRater::rateExcess(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.EXCESS", 0.95);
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

double ApacCargoClauseRater::rateLevyForPeril(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.LEVYFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateDiscount(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.DISCOUNT", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoClauseRater::rateLoadingForTerm(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.LOADINGFORTERM", 0.95);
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

double ApacCargoClauseRater::rateSurchargeForPeril(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.SURCHARGEFORPERIL", 0.85);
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

double ApacCargoClauseRater::rateBrokerageByRoute(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.BROKERAGEBYROUTE", 1.10);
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

double ApacCargoClauseRater::rateDiscountForTerm(const ApacCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CLAUSE.DISCOUNTFORTERM", 0.85);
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

}  // namespace qnm::pricing
