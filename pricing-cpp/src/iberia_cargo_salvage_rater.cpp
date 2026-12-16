// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoSalvageRater::IberiaCargoSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo salvage");
    }
}

double IberiaCargoSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoSalvageRater::baseRate(const IberiaCargoSalvageInput& in) const {
    const double rate = lookup("IBERIA_CARGO_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaCargoSalvageRater::validate(const IberiaCargoSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaCargoSalvageRater::rateBrokerageByRoute(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.BROKERAGEBYROUTE", 0.95);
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

double IberiaCargoSalvageRater::rateReserveByAge(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.RESERVEBYAGE", 1.00);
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

double IberiaCargoSalvageRater::rateCommissionForTerm(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.COMMISSIONFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSalvageRater::rateDiscountForTerm(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.DISCOUNTFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSalvageRater::rateLoadingByRoute(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.LOADINGBYROUTE", 0.95);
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

double IberiaCargoSalvageRater::rateCommissionByClass(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSalvageRater::rateReserveByRoute(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.RESERVEBYROUTE", 1.00);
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

double IberiaCargoSalvageRater::rateLoadingForTerm(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.LOADINGFORTERM", 1.25);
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

double IberiaCargoSalvageRater::rateLoadingByAge(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.LOADINGBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSalvageRater::rateLevyForPeril(const IberiaCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SALVAGE.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
