// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityRateRater::AmerLiabilityRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability rate");
    }
}

double AmerLiabilityRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityRateRater::baseRate(const AmerLiabilityRateInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerLiabilityRateRater::validate(const AmerLiabilityRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerLiabilityRateRater::rateCommissionByRoute(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateReserveByRoute(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.RESERVEBYROUTE", 0.85);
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

double AmerLiabilityRateRater::rateDiscountByRoute(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateReserveForTerm(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateExcessForTerm(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.EXCESSFORTERM", 0.85);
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

double AmerLiabilityRateRater::rateDiscountForPeril(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.DISCOUNTFORPERIL", 1.25);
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

double AmerLiabilityRateRater::rateSurcharge(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.SURCHARGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateReserveByAge(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateExcess(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.EXCESS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateReserveForPeril(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.RESERVEFORPERIL", 1.10);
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

double AmerLiabilityRateRater::rateBrokerageByRoute(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.BROKERAGEBYROUTE", 1.10);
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

double AmerLiabilityRateRater::rateLoadingForPeril(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.LOADINGFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRateRater::rateDiscount(const AmerLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RATE.DISCOUNT", 0.85);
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

}  // namespace qnm::pricing
