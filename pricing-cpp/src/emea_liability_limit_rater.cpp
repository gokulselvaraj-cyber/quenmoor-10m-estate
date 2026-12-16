// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityLimitRater::EmeaLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability limit");
    }
}

double EmeaLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityLimitRater::baseRate(const EmeaLiabilityLimitInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityLimitRater::validate(const EmeaLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaLiabilityLimitRater::rateSurchargeByClass(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.SURCHARGEBYCLASS", 0.95);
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

double EmeaLiabilityLimitRater::rateLoadingByAge(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.LOADINGBYAGE", 1.00);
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

double EmeaLiabilityLimitRater::rateDiscountForTerm(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.DISCOUNTFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateExcessForTerm(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateLoading(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.LOADING", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateBrokerageByRoute(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateExcessByAge(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.EXCESSBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateExcessByRoute(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateCommissionForTerm(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.COMMISSIONFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateReserveForTerm(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.RESERVEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateReserveByAge(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateSurchargeByAge(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLimitRater::rateLevy(const EmeaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LIMIT.LEVY", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
