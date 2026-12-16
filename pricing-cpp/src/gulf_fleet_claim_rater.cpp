// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetClaimRater::GulfFleetClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet claim");
    }
}

double GulfFleetClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetClaimRater::baseRate(const GulfFleetClaimInput& in) const {
    const double rate = lookup("GULF_FLEET_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfFleetClaimRater::validate(const GulfFleetClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfFleetClaimRater::rateSurchargeForTerm(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.SURCHARGEFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetClaimRater::rateCommission(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.COMMISSION", 0.95);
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

double GulfFleetClaimRater::rateSurchargeByAge(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.SURCHARGEBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetClaimRater::rateLoadingByClass(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.LOADINGBYCLASS", 1.00);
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

double GulfFleetClaimRater::rateLoading(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.LOADING", 0.95);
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

double GulfFleetClaimRater::rateExcessByClass(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetClaimRater::rateSurchargeByRoute(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.SURCHARGEBYROUTE", 1.25);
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

double GulfFleetClaimRater::rateExcessForPeril(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.EXCESSFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetClaimRater::rateSurcharge(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.SURCHARGE", 0.85);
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

double GulfFleetClaimRater::rateCommissionForTerm(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.COMMISSIONFORTERM", 1.10);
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

double GulfFleetClaimRater::rateDiscountByRoute(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.DISCOUNTBYROUTE", 1.00);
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

double GulfFleetClaimRater::rateCommissionByClass(const GulfFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CLAIM.COMMISSIONBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
