// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerClaimRater::AmerBrokerClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker claim");
    }
}

double AmerBrokerClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerClaimRater::baseRate(const AmerBrokerClaimInput& in) const {
    const double rate = lookup("AMER_BROKER_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerClaimRater::validate(const AmerBrokerClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerBrokerClaimRater::rateDiscountByRoute(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.DISCOUNTBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerClaimRater::rateDiscountForPeril(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.DISCOUNTFORPERIL", 0.85);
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

double AmerBrokerClaimRater::rateLoadingByAge(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.LOADINGBYAGE", 0.85);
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

double AmerBrokerClaimRater::rateSurcharge(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.SURCHARGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerClaimRater::rateDiscountByAge(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.DISCOUNTBYAGE", 1.00);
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

double AmerBrokerClaimRater::rateCommissionByRoute(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.COMMISSIONBYROUTE", 1.25);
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

double AmerBrokerClaimRater::rateExcessByRoute(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.EXCESSBYROUTE", 1.10);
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

double AmerBrokerClaimRater::rateLoadingForTerm(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.LOADINGFORTERM", 1.10);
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

double AmerBrokerClaimRater::rateReserveByRoute(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.RESERVEBYROUTE", 1.00);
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

double AmerBrokerClaimRater::rateBrokerageForTerm(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerClaimRater::rateExcessByClass(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.EXCESSBYCLASS", 0.95);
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

double AmerBrokerClaimRater::rateSurchargeByClass(const AmerBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CLAIM.SURCHARGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
