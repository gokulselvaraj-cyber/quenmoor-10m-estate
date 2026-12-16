// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitVoyageRater::AmerTransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit voyage");
    }
}

double AmerTransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitVoyageRater::baseRate(const AmerTransitVoyageInput& in) const {
    const double rate = lookup("AMER_TRANSIT_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitVoyageRater::validate(const AmerTransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerTransitVoyageRater::rateReserveForPeril(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.RESERVEFORPERIL", 1.10);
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

double AmerTransitVoyageRater::rateCommission(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.COMMISSION", 0.95);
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

double AmerTransitVoyageRater::rateDiscount(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.DISCOUNT", 0.85);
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

double AmerTransitVoyageRater::rateBrokerageByAge(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitVoyageRater::rateDiscountByAge(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.DISCOUNTBYAGE", 1.10);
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

double AmerTransitVoyageRater::rateExcess(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.EXCESS", 1.00);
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

double AmerTransitVoyageRater::rateDiscountForPeril(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitVoyageRater::rateReserveByClass(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.RESERVEBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitVoyageRater::rateBrokerageByClass(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.BROKERAGEBYCLASS", 1.00);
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

double AmerTransitVoyageRater::rateSurchargeByClass(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitVoyageRater::rateLoading(const AmerTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_VOYAGE.LOADING", 1.10);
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

}  // namespace qnm::pricing
