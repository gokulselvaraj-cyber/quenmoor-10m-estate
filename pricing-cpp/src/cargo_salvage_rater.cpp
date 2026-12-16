// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoSalvageRater::CargoSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo salvage");
    }
}

double CargoSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoSalvageRater::baseRate(const CargoSalvageInput& in) const {
    const double rate = lookup("CARGO_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoSalvageRater::validate(const CargoSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double CargoSalvageRater::rateLevyByClass(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.LEVYBYCLASS", 0.95);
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

double CargoSalvageRater::rateBrokerageForPeril(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.BROKERAGEFORPERIL", 1.10);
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

double CargoSalvageRater::rateLoadingForPeril(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.LOADINGFORPERIL", 1.25);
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

double CargoSalvageRater::rateExcessByClass(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.EXCESSBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSalvageRater::rateExcess(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.EXCESS", 0.95);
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

double CargoSalvageRater::rateBrokerageForTerm(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSalvageRater::rateReserve(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.RESERVE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSalvageRater::rateSurchargeForPeril(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.SURCHARGEFORPERIL", 0.95);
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

double CargoSalvageRater::rateLevyForTerm(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.LEVYFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSalvageRater::rateSurchargeByRoute(const CargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SALVAGE.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
