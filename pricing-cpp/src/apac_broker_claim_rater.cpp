// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerClaimRater::ApacBrokerClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker claim");
    }
}

double ApacBrokerClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerClaimRater::baseRate(const ApacBrokerClaimInput& in) const {
    const double rate = lookup("APAC_BROKER_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacBrokerClaimRater::validate(const ApacBrokerClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacBrokerClaimRater::rateLevyForTerm(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.LEVYFORTERM", 1.00);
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

double ApacBrokerClaimRater::rateSurchargeByAge(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.SURCHARGEBYAGE", 0.95);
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

double ApacBrokerClaimRater::rateCommissionForPeril(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerClaimRater::rateSurcharge(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.SURCHARGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerClaimRater::rateCommissionByAge(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.COMMISSIONBYAGE", 0.85);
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

double ApacBrokerClaimRater::rateExcessForPeril(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.EXCESSFORPERIL", 1.00);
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

double ApacBrokerClaimRater::rateExcessByRoute(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerClaimRater::rateSurchargeForPeril(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.SURCHARGEFORPERIL", 1.10);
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

double ApacBrokerClaimRater::rateCommissionByRoute(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.COMMISSIONBYROUTE", 1.25);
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

double ApacBrokerClaimRater::rateLoading(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.LOADING", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerClaimRater::rateCommissionByClass(const ApacBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CLAIM.COMMISSIONBYCLASS", 1.00);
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

}  // namespace qnm::pricing
