// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityBinderRater::LiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability binder");
    }
}

double LiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityBinderRater::baseRate(const LiabilityBinderInput& in) const {
    const double rate = lookup("LIABILITY_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> LiabilityBinderRater::validate(const LiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double LiabilityBinderRater::rateCommissionByRoute(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.COMMISSIONBYROUTE", 1.00);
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

double LiabilityBinderRater::rateBrokerageByAge(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.BROKERAGEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateSurchargeByRoute(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.SURCHARGEBYROUTE", 0.95);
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

double LiabilityBinderRater::rateCommissionByAge(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.COMMISSIONBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateLoadingByRoute(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.LOADINGBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateLevy(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.LEVY", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateCommissionForTerm(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateLevyForTerm(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.LEVYFORTERM", 1.25);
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

double LiabilityBinderRater::rateDiscount(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.DISCOUNT", 1.25);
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

double LiabilityBinderRater::rateExcessByRoute(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.EXCESSBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBinderRater::rateExcessForTerm(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.EXCESSFORTERM", 1.25);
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

double LiabilityBinderRater::rateCommissionForPeril(const LiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BINDER.COMMISSIONFORPERIL", 1.25);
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

}  // namespace qnm::pricing
