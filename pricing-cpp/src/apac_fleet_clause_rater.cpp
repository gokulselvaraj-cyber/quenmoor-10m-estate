// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetClauseRater::ApacFleetClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet clause");
    }
}

double ApacFleetClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetClauseRater::baseRate(const ApacFleetClauseInput& in) const {
    const double rate = lookup("APAC_FLEET_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacFleetClauseRater::validate(const ApacFleetClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacFleetClauseRater::rateLoadingByAge(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.LOADINGBYAGE", 1.00);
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

double ApacFleetClauseRater::rateLoadingForPeril(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.LOADINGFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateCommissionForTerm(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.COMMISSIONFORTERM", 1.10);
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

double ApacFleetClauseRater::rateLoadingByClass(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.LOADINGBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateBrokerageForPeril(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateLevyByClass(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.LEVYBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateReserveForPeril(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.RESERVEFORPERIL", 0.95);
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

double ApacFleetClauseRater::rateBrokerageForTerm(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateExcessForPeril(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateReserveByClass(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.RESERVEBYCLASS", 0.85);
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

double ApacFleetClauseRater::rateCommissionByClass(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.COMMISSIONBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClauseRater::rateDiscountForTerm(const ApacFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAUSE.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
