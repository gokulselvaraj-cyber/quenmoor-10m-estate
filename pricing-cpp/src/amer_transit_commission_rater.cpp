// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitCommissionRater::AmerTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit commission");
    }
}

double AmerTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitCommissionRater::baseRate(const AmerTransitCommissionInput& in) const {
    const double rate = lookup("AMER_TRANSIT_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitCommissionRater::validate(const AmerTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerTransitCommissionRater::rateLoadingForPeril(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateLevy(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.LEVY", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateSurchargeForPeril(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.SURCHARGEFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateSurchargeByClass(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateSurchargeByRoute(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateExcessByClass(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateExcessForTerm(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.EXCESSFORTERM", 1.00);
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

double AmerTransitCommissionRater::rateDiscountByRoute(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCommissionRater::rateLevyByAge(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.LEVYBYAGE", 1.00);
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

double AmerTransitCommissionRater::rateReserveByClass(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.RESERVEBYCLASS", 0.95);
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

double AmerTransitCommissionRater::rateCommission(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.COMMISSION", 1.00);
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

double AmerTransitCommissionRater::rateLoadingForTerm(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.LOADINGFORTERM", 1.00);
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

double AmerTransitCommissionRater::rateLoadingByRoute(const AmerTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COMMISSION.LOADINGBYROUTE", 0.95);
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
