// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitClaimRater::IberiaTransitClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit claim");
    }
}

double IberiaTransitClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitClaimRater::baseRate(const IberiaTransitClaimInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitClaimRater::validate(const IberiaTransitClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaTransitClaimRater::rateReserveForTerm(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitClaimRater::rateCommissionByClass(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.COMMISSIONBYCLASS", 1.00);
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

double IberiaTransitClaimRater::rateReserveByRoute(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitClaimRater::rateExcessForTerm(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.EXCESSFORTERM", 1.10);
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

double IberiaTransitClaimRater::rateCommissionByRoute(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitClaimRater::rateSurchargeForPeril(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.SURCHARGEFORPERIL", 0.95);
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

double IberiaTransitClaimRater::rateBrokerageByAge(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.BROKERAGEBYAGE", 0.85);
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

double IberiaTransitClaimRater::rateDiscountByRoute(const IberiaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CLAIM.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
