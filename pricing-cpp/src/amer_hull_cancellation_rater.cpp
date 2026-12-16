// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCancellationRater::AmerHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull cancellation");
    }
}

double AmerHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCancellationRater::baseRate(const AmerHullCancellationInput& in) const {
    const double rate = lookup("AMER_HULL_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullCancellationRater::validate(const AmerHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerHullCancellationRater::rateBrokerageForPeril(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateCommissionByRoute(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.COMMISSIONBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateLevyForTerm(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.LEVYFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateCommissionByClass(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.COMMISSIONBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateReserveByClass(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.RESERVEBYCLASS", 0.95);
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

double AmerHullCancellationRater::rateLevyByClass(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.LEVYBYCLASS", 1.10);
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

double AmerHullCancellationRater::rateCommissionForPeril(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.COMMISSIONFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateDiscountByAge(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.DISCOUNTBYAGE", 0.85);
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

double AmerHullCancellationRater::rateDiscountForTerm(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.DISCOUNTFORTERM", 1.00);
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

double AmerHullCancellationRater::rateExcessForPeril(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.EXCESSFORPERIL", 1.25);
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

double AmerHullCancellationRater::rateBrokerageByClass(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCancellationRater::rateSurchargeForPeril(const AmerHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CANCELLATION.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
