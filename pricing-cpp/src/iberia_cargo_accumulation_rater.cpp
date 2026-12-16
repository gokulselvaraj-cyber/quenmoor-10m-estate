// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoAccumulationRater::IberiaCargoAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo accumulation");
    }
}

double IberiaCargoAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoAccumulationRater::baseRate(const IberiaCargoAccumulationInput& in) const {
    const double rate = lookup("IBERIA_CARGO_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoAccumulationRater::validate(const IberiaCargoAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaCargoAccumulationRater::rateReserveByClass(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.RESERVEBYCLASS", 1.00);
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

double IberiaCargoAccumulationRater::rateLoadingByRoute(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.LOADINGBYROUTE", 1.25);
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

double IberiaCargoAccumulationRater::rateDiscountByRoute(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.DISCOUNTBYROUTE", 0.85);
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

double IberiaCargoAccumulationRater::rateLoadingByAge(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.LOADINGBYAGE", 1.25);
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

double IberiaCargoAccumulationRater::rateLoadingForPeril(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.LOADINGFORPERIL", 1.25);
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

double IberiaCargoAccumulationRater::rateExcessByRoute(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.EXCESSBYROUTE", 0.85);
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

double IberiaCargoAccumulationRater::rateCommissionByAge(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.COMMISSIONBYAGE", 1.25);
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

double IberiaCargoAccumulationRater::rateExcessByClass(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.EXCESSBYCLASS", 1.25);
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

double IberiaCargoAccumulationRater::rateBrokerageForPeril(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAccumulationRater::rateSurchargeForTerm(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAccumulationRater::rateLevyByAge(const IberiaCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ACCUMULATION.LEVYBYAGE", 1.25);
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

}  // namespace qnm::pricing
