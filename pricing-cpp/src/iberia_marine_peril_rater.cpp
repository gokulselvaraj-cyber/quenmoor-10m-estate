// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarinePerilRater::IberiaMarinePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine peril");
    }
}

double IberiaMarinePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarinePerilRater::baseRate(const IberiaMarinePerilInput& in) const {
    const double rate = lookup("IBERIA_MARINE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaMarinePerilRater::validate(const IberiaMarinePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaMarinePerilRater::rateSurchargeForTerm(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateLoadingByClass(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.LOADINGBYCLASS", 0.95);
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

double IberiaMarinePerilRater::rateLevyByAge(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateLevyByRoute(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.LEVYBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateExcessByRoute(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.EXCESSBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateDiscountForPeril(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.DISCOUNTFORPERIL", 1.00);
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

double IberiaMarinePerilRater::rateLevyForPeril(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.LEVYFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateExcessByAge(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.EXCESSBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePerilRater::rateExcessForPeril(const IberiaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PERIL.EXCESSFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
