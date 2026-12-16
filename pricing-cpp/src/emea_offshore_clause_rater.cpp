// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreClauseRater::EmeaOffshoreClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore clause");
    }
}

double EmeaOffshoreClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreClauseRater::baseRate(const EmeaOffshoreClauseInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreClauseRater::validate(const EmeaOffshoreClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaOffshoreClauseRater::rateDiscountByClass(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.DISCOUNTBYCLASS", 1.10);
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

double EmeaOffshoreClauseRater::rateSurcharge(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.SURCHARGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreClauseRater::rateDiscount(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.DISCOUNT", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreClauseRater::rateSurchargeByClass(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreClauseRater::rateCommissionByClass(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreClauseRater::rateCommissionForTerm(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreClauseRater::rateLevyForPeril(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.LEVYFORPERIL", 0.95);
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

double EmeaOffshoreClauseRater::rateSurchargeByRoute(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.SURCHARGEBYROUTE", 0.85);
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

double EmeaOffshoreClauseRater::rateCommissionByRoute(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.COMMISSIONBYROUTE", 1.00);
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

double EmeaOffshoreClauseRater::rateDiscountForPeril(const EmeaOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CLAUSE.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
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
