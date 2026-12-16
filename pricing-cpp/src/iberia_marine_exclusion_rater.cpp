// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineExclusionRater::IberiaMarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine exclusion");
    }
}

double IberiaMarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineExclusionRater::baseRate(const IberiaMarineExclusionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaMarineExclusionRater::validate(const IberiaMarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaMarineExclusionRater::rateCommissionForPeril(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.COMMISSIONFORPERIL", 1.00);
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

double IberiaMarineExclusionRater::rateDiscountByAge(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.DISCOUNTBYAGE", 0.85);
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

double IberiaMarineExclusionRater::rateLoadingForPeril(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExclusionRater::rateSurchargeByRoute(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.SURCHARGEBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExclusionRater::rateExcessByRoute(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.EXCESSBYROUTE", 1.10);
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

double IberiaMarineExclusionRater::rateLevyForTerm(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.LEVYFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExclusionRater::rateCommissionByAge(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.COMMISSIONBYAGE", 0.95);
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

double IberiaMarineExclusionRater::rateBrokerage(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.BROKERAGE", 1.00);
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

double IberiaMarineExclusionRater::rateLevy(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.LEVY", 1.10);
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

double IberiaMarineExclusionRater::rateCommission(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.COMMISSION", 0.85);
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

double IberiaMarineExclusionRater::rateSurcharge(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.SURCHARGE", 1.10);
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

double IberiaMarineExclusionRater::rateExcessForTerm(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExclusionRater::rateCommissionByClass(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.COMMISSIONBYCLASS", 0.85);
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

double IberiaMarineExclusionRater::rateSurchargeForPeril(const IberiaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCLUSION.SURCHARGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
