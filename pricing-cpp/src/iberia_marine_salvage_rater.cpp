// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineSalvageRater::IberiaMarineSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine salvage");
    }
}

double IberiaMarineSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineSalvageRater::baseRate(const IberiaMarineSalvageInput& in) const {
    const double rate = lookup("IBERIA_MARINE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaMarineSalvageRater::validate(const IberiaMarineSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaMarineSalvageRater::rateDiscountByAge(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSalvageRater::rateLevyByAge(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.LEVYBYAGE", 0.85);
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

double IberiaMarineSalvageRater::rateBrokerageByRoute(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSalvageRater::rateLoading(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.LOADING", 1.00);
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

double IberiaMarineSalvageRater::rateCommissionByAge(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSalvageRater::rateReserveForPeril(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSalvageRater::rateLoadingByClass(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.LOADINGBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSalvageRater::rateSurchargeByRoute(const IberiaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SALVAGE.SURCHARGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
