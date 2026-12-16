// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineEndorsementRater::AmerMarineEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine endorsement");
    }
}

double AmerMarineEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineEndorsementRater::baseRate(const AmerMarineEndorsementInput& in) const {
    const double rate = lookup("AMER_MARINE_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineEndorsementRater::validate(const AmerMarineEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerMarineEndorsementRater::rateLoadingByRoute(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateReserveByRoute(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.RESERVEBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateExcessByRoute(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.EXCESSBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateBrokerageForTerm(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateCommissionForTerm(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.COMMISSIONFORTERM", 1.00);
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

double AmerMarineEndorsementRater::rateReserveByClass(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.RESERVEBYCLASS", 1.00);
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

double AmerMarineEndorsementRater::rateSurchargeByAge(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.SURCHARGEBYAGE", 0.95);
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

double AmerMarineEndorsementRater::rateReserve(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.RESERVE", 0.95);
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

double AmerMarineEndorsementRater::rateDiscountByAge(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.DISCOUNTBYAGE", 1.25);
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

double AmerMarineEndorsementRater::rateDiscountByClass(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateBrokerageByAge(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineEndorsementRater::rateLoadingByAge(const AmerMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ENDORSEMENT.LOADINGBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
