// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityClaimRater::EmeaLiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability claim");
    }
}

double EmeaLiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityClaimRater::baseRate(const EmeaLiabilityClaimInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityClaimRater::validate(const EmeaLiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaLiabilityClaimRater::rateSurchargeForPeril(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.SURCHARGEFORPERIL", 0.85);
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

double EmeaLiabilityClaimRater::rateCommission(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.COMMISSION", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityClaimRater::rateExcessByRoute(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.EXCESSBYROUTE", 1.00);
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

double EmeaLiabilityClaimRater::rateCommissionForTerm(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityClaimRater::rateBrokerageByRoute(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.BROKERAGEBYROUTE", 0.85);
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

double EmeaLiabilityClaimRater::rateBrokerageByAge(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityClaimRater::rateReserveForPeril(const EmeaLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAIM.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
