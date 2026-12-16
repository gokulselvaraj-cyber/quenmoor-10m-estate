// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineExclusionRater::NordicMarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine exclusion");
    }
}

double NordicMarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineExclusionRater::baseRate(const NordicMarineExclusionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicMarineExclusionRater::validate(const NordicMarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicMarineExclusionRater::rateDiscountForTerm(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExclusionRater::rateCommissionForPeril(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.COMMISSIONFORPERIL", 0.85);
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

double NordicMarineExclusionRater::rateBrokerageByAge(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExclusionRater::rateSurchargeForTerm(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.SURCHARGEFORTERM", 0.95);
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

double NordicMarineExclusionRater::rateExcessByRoute(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.EXCESSBYROUTE", 1.25);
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

double NordicMarineExclusionRater::rateDiscount(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.DISCOUNT", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExclusionRater::rateLoadingForPeril(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.LOADINGFORPERIL", 1.25);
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

double NordicMarineExclusionRater::rateExcessForPeril(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExclusionRater::rateLevyByAge(const NordicMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCLUSION.LEVYBYAGE", 1.25);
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

}  // namespace qnm::pricing
