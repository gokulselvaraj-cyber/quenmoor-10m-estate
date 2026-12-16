// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerExclusionRater::AmerBrokerExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker exclusion");
    }
}

double AmerBrokerExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerExclusionRater::baseRate(const AmerBrokerExclusionInput& in) const {
    const double rate = lookup("AMER_BROKER_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerBrokerExclusionRater::validate(const AmerBrokerExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerBrokerExclusionRater::rateBrokerageByClass(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExclusionRater::rateLoading(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.LOADING", 1.25);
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

double AmerBrokerExclusionRater::rateSurchargeByAge(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExclusionRater::rateDiscountByRoute(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.DISCOUNTBYROUTE", 1.10);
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

double AmerBrokerExclusionRater::rateLoadingForTerm(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.LOADINGFORTERM", 0.85);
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

double AmerBrokerExclusionRater::rateCommission(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.COMMISSION", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExclusionRater::rateCommissionByClass(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.COMMISSIONBYCLASS", 1.10);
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

double AmerBrokerExclusionRater::rateExcessByAge(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.EXCESSBYAGE", 0.95);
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

double AmerBrokerExclusionRater::rateLevyByRoute(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExclusionRater::rateBrokerage(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.BROKERAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExclusionRater::rateSurchargeForTerm(const AmerBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCLUSION.SURCHARGEFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
