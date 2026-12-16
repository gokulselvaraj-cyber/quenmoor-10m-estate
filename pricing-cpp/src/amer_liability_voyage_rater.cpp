// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityVoyageRater::AmerLiabilityVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability voyage");
    }
}

double AmerLiabilityVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityVoyageRater::baseRate(const AmerLiabilityVoyageInput& in) const {
    const double rate = lookup("AMER_LIABILITY_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerLiabilityVoyageRater::validate(const AmerLiabilityVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerLiabilityVoyageRater::rateBrokerageByAge(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.BROKERAGEBYAGE", 1.25);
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

double AmerLiabilityVoyageRater::rateDiscountForPeril(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.DISCOUNTFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVoyageRater::rateCommissionByClass(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.COMMISSIONBYCLASS", 0.85);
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

double AmerLiabilityVoyageRater::rateReserveForTerm(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.RESERVEFORTERM", 0.95);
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

double AmerLiabilityVoyageRater::rateLevyForPeril(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.LEVYFORPERIL", 1.10);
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

double AmerLiabilityVoyageRater::rateLoadingByAge(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVoyageRater::rateLevyByClass(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.LEVYBYCLASS", 1.00);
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

double AmerLiabilityVoyageRater::rateReserve(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.RESERVE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVoyageRater::rateSurchargeForPeril(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.SURCHARGEFORPERIL", 1.25);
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

double AmerLiabilityVoyageRater::rateDiscount(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.DISCOUNT", 1.00);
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

double AmerLiabilityVoyageRater::rateLoading(const AmerLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VOYAGE.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
