// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullClaimRater::IberiaHullClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull claim");
    }
}

double IberiaHullClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullClaimRater::baseRate(const IberiaHullClaimInput& in) const {
    const double rate = lookup("IBERIA_HULL_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullClaimRater::validate(const IberiaHullClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaHullClaimRater::rateDiscountForTerm(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.DISCOUNTFORTERM", 0.85);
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

double IberiaHullClaimRater::rateExcessByAge(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.EXCESSBYAGE", 1.00);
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

double IberiaHullClaimRater::rateLevyByRoute(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.LEVYBYROUTE", 1.10);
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

double IberiaHullClaimRater::rateReserveForTerm(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.RESERVEFORTERM", 0.85);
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

double IberiaHullClaimRater::rateSurchargeByAge(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullClaimRater::rateBrokerageByAge(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.BROKERAGEBYAGE", 0.95);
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

double IberiaHullClaimRater::rateExcessByRoute(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.EXCESSBYROUTE", 0.85);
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

double IberiaHullClaimRater::rateLoadingForTerm(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.LOADINGFORTERM", 0.95);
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

double IberiaHullClaimRater::rateSurchargeByRoute(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.SURCHARGEBYROUTE", 0.85);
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

double IberiaHullClaimRater::rateReserveByRoute(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.RESERVEBYROUTE", 1.00);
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

double IberiaHullClaimRater::rateDiscount(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.DISCOUNT", 1.10);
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

double IberiaHullClaimRater::rateCommissionForTerm(const IberiaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAIM.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
