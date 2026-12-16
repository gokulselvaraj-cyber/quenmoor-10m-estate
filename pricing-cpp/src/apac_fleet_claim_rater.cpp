// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetClaimRater::ApacFleetClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet claim");
    }
}

double ApacFleetClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetClaimRater::baseRate(const ApacFleetClaimInput& in) const {
    const double rate = lookup("APAC_FLEET_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacFleetClaimRater::validate(const ApacFleetClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacFleetClaimRater::rateReserve(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.RESERVE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateBrokerageByClass(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.BROKERAGEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateExcessByAge(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.EXCESSBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateLoading(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.LOADING", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateLoadingForTerm(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.LOADINGFORTERM", 0.85);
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

double ApacFleetClaimRater::rateExcessByRoute(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.EXCESSBYROUTE", 1.10);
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

double ApacFleetClaimRater::rateExcess(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.EXCESS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateLoadingForPeril(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.LOADINGFORPERIL", 1.00);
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

double ApacFleetClaimRater::rateLevyByAge(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.LEVYBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateSurchargeByAge(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.SURCHARGEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateLevy(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.LEVY", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateExcessForTerm(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetClaimRater::rateDiscountByRoute(const ApacFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CLAIM.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
