// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitBinderRater::AmerTransitBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit binder");
    }
}

double AmerTransitBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitBinderRater::baseRate(const AmerTransitBinderInput& in) const {
    const double rate = lookup("AMER_TRANSIT_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerTransitBinderRater::validate(const AmerTransitBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitBinderRater::rateSurchargeForPeril(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBinderRater::rateDiscountForTerm(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.DISCOUNTFORTERM", 1.00);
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

double AmerTransitBinderRater::rateExcess(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.EXCESS", 0.85);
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

double AmerTransitBinderRater::rateExcessByRoute(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.EXCESSBYROUTE", 1.10);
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

double AmerTransitBinderRater::rateReserveByRoute(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.RESERVEBYROUTE", 1.00);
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

double AmerTransitBinderRater::rateSurcharge(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.SURCHARGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBinderRater::rateCommissionByAge(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.COMMISSIONBYAGE", 1.10);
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

double AmerTransitBinderRater::rateLevyForTerm(const AmerTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BINDER.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
