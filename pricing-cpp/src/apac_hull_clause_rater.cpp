// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullClauseRater::ApacHullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull clause");
    }
}

double ApacHullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullClauseRater::baseRate(const ApacHullClauseInput& in) const {
    const double rate = lookup("APAC_HULL_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullClauseRater::validate(const ApacHullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacHullClauseRater::rateCommissionForTerm(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.COMMISSIONFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateSurchargeForTerm(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.SURCHARGEFORTERM", 0.95);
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

double ApacHullClauseRater::rateLevyByRoute(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.LEVYBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateSurcharge(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.SURCHARGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateExcess(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.EXCESS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateLoadingForPeril(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateBrokerageByClass(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateReserveForPeril(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateCommissionForPeril(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.COMMISSIONFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateExcessByRoute(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateDiscountByClass(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullClauseRater::rateCommissionByAge(const ApacHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CLAUSE.COMMISSIONBYAGE", 1.25);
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

}  // namespace qnm::pricing
