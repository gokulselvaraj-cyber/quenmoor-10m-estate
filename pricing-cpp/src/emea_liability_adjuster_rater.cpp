// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityAdjusterRater::EmeaLiabilityAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability adjuster");
    }
}

double EmeaLiabilityAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityAdjusterRater::baseRate(const EmeaLiabilityAdjusterInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaLiabilityAdjusterRater::validate(const EmeaLiabilityAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaLiabilityAdjusterRater::rateLevyByRoute(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateReserveForPeril(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateBrokerageForTerm(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.BROKERAGEFORTERM", 0.85);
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

double EmeaLiabilityAdjusterRater::rateSurchargeForTerm(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.SURCHARGEFORTERM", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateCommissionForPeril(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.COMMISSIONFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateLoadingForPeril(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateDiscount(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.DISCOUNT", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAdjusterRater::rateLevyByAge(const EmeaLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ADJUSTER.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
