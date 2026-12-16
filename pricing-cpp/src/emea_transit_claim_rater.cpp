// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitClaimRater::EmeaTransitClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit claim");
    }
}

double EmeaTransitClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitClaimRater::baseRate(const EmeaTransitClaimInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaTransitClaimRater::validate(const EmeaTransitClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaTransitClaimRater::rateExcessByClass(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateLevy(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LEVY", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateLoadingForTerm(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateBrokerageByAge(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateLevyByClass(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateReserveByClass(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateCommission(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.COMMISSION", 0.85);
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

double EmeaTransitClaimRater::rateLevyForPeril(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LEVYFORPERIL", 0.85);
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

double EmeaTransitClaimRater::rateLevyForTerm(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LEVYFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateLevyByRoute(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LEVYBYROUTE", 1.25);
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

double EmeaTransitClaimRater::rateLoadingByClass(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.LOADINGBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClaimRater::rateSurchargeByRoute(const EmeaTransitClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAIM.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
