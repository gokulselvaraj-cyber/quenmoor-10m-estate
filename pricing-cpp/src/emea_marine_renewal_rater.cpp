// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineRenewalRater::EmeaMarineRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine renewal");
    }
}

double EmeaMarineRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineRenewalRater::baseRate(const EmeaMarineRenewalInput& in) const {
    const double rate = lookup("EMEA_MARINE_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaMarineRenewalRater::validate(const EmeaMarineRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaMarineRenewalRater::rateExcessForPeril(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateDiscountByRoute(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateLevy(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.LEVY", 1.10);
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

double EmeaMarineRenewalRater::rateCommissionForPeril(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateSurchargeByRoute(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateLevyForTerm(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.LEVYFORTERM", 1.00);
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

double EmeaMarineRenewalRater::rateExcessByAge(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateReserve(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.RESERVE", 0.95);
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

double EmeaMarineRenewalRater::rateLevyForPeril(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.LEVYFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRenewalRater::rateBrokerageByAge(const EmeaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RENEWAL.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
