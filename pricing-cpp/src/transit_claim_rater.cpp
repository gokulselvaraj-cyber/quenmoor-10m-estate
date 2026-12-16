// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitClaimRater::TransitClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit claim");
    }
}

double TransitClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitClaimRater::baseRate(const TransitClaimInput& in) const {
    const double rate = lookup("TRANSIT_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> TransitClaimRater::validate(const TransitClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double TransitClaimRater::rateLevy(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.LEVY", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateLevyForTerm(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.LEVYFORTERM", 1.00);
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

double TransitClaimRater::rateDiscountForTerm(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.DISCOUNTFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateExcess(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.EXCESS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateLevyForPeril(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateLoadingByRoute(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.LOADINGBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateBrokerageByClass(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.BROKERAGEBYCLASS", 0.85);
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

double TransitClaimRater::rateBrokerageForTerm(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.BROKERAGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateLoadingByClass(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.LOADINGBYCLASS", 0.95);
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

double TransitClaimRater::rateSurchargeByRoute(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.SURCHARGEBYROUTE", 1.25);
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

double TransitClaimRater::rateExcessByClass(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.EXCESSBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateDiscountByRoute(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClaimRater::rateReserveByRoute(const TransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAIM.RESERVEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
