// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreClauseRater::AmerOffshoreClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore clause");
    }
}

double AmerOffshoreClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreClauseRater::baseRate(const AmerOffshoreClauseInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerOffshoreClauseRater::validate(const AmerOffshoreClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerOffshoreClauseRater::rateBrokerageByAge(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.BROKERAGEBYAGE", 1.00);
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

double AmerOffshoreClauseRater::rateLevy(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.LEVY", 0.85);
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

double AmerOffshoreClauseRater::rateLoadingByRoute(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.LOADINGBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClauseRater::rateLoading(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.LOADING", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClauseRater::rateReserveByAge(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.RESERVEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClauseRater::rateReserveForTerm(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.RESERVEFORTERM", 1.10);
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

double AmerOffshoreClauseRater::rateCommissionByAge(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClauseRater::rateCommissionForTerm(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.COMMISSIONFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClauseRater::rateLevyForPeril(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.LEVYFORPERIL", 0.95);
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

double AmerOffshoreClauseRater::rateDiscountForTerm(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.DISCOUNTFORTERM", 0.95);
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

double AmerOffshoreClauseRater::rateSurchargeByRoute(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.SURCHARGEBYROUTE", 1.10);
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

double AmerOffshoreClauseRater::rateExcessByClass(const AmerOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAUSE.EXCESSBYCLASS", 1.25);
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

}  // namespace qnm::pricing
