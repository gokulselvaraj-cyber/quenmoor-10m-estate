// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitClaimRater::ApacTransitClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit claim");
    }
}

double ApacTransitClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitClaimRater::baseRate(const ApacTransitClaimInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitClaimRater::validate(const ApacTransitClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacTransitClaimRater::rateLevyForTerm(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.LEVYFORTERM", 1.25);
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

double ApacTransitClaimRater::rateLoadingByRoute(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.LOADINGBYROUTE", 0.95);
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

double ApacTransitClaimRater::rateCommission(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.COMMISSION", 1.25);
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

double ApacTransitClaimRater::rateReserve(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.RESERVE", 1.25);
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

double ApacTransitClaimRater::rateReserveByRoute(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.RESERVEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClaimRater::rateDiscountForPeril(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.DISCOUNTFORPERIL", 0.85);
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

double ApacTransitClaimRater::rateSurchargeForPeril(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClaimRater::rateCommissionByAge(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.COMMISSIONBYAGE", 1.10);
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

double ApacTransitClaimRater::rateCommissionForTerm(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.COMMISSIONFORTERM", 0.85);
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

double ApacTransitClaimRater::rateDiscountByClass(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClaimRater::rateLevyByRoute(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.LEVYBYROUTE", 0.95);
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

double ApacTransitClaimRater::rateCommissionByClass(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClaimRater::rateLoadingForTerm(const ApacTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAIM.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
