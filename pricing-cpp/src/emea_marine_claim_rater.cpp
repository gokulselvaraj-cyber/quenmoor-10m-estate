// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineClaimRater::EmeaMarineClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine claim");
    }
}

double EmeaMarineClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineClaimRater::baseRate(const EmeaMarineClaimInput& in) const {
    const double rate = lookup("EMEA_MARINE_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineClaimRater::validate(const EmeaMarineClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaMarineClaimRater::rateExcess(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.EXCESS", 1.00);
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

double EmeaMarineClaimRater::rateReserveForPeril(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.RESERVEFORPERIL", 0.95);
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

double EmeaMarineClaimRater::rateBrokerageForTerm(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.BROKERAGEFORTERM", 0.85);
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

double EmeaMarineClaimRater::rateExcessForTerm(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineClaimRater::rateBrokerageByRoute(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.BROKERAGEBYROUTE", 1.10);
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

double EmeaMarineClaimRater::rateLoading(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.LOADING", 0.85);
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

double EmeaMarineClaimRater::rateDiscountByClass(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.DISCOUNTBYCLASS", 1.00);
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

double EmeaMarineClaimRater::rateReserveByAge(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.RESERVEBYAGE", 1.00);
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

double EmeaMarineClaimRater::rateDiscountByRoute(const EmeaMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAIM.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
