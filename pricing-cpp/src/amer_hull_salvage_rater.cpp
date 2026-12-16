// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullSalvageRater::AmerHullSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull salvage");
    }
}

double AmerHullSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullSalvageRater::baseRate(const AmerHullSalvageInput& in) const {
    const double rate = lookup("AMER_HULL_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerHullSalvageRater::validate(const AmerHullSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerHullSalvageRater::rateLevyByClass(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.LEVYBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSalvageRater::rateBrokerage(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.BROKERAGE", 1.00);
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

double AmerHullSalvageRater::rateReserveForTerm(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.RESERVEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSalvageRater::rateLoading(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.LOADING", 1.25);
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

double AmerHullSalvageRater::rateLoadingByClass(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.LOADINGBYCLASS", 0.95);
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

double AmerHullSalvageRater::rateBrokerageByAge(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.BROKERAGEBYAGE", 1.10);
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

double AmerHullSalvageRater::rateCommissionForPeril(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSalvageRater::rateLoadingForTerm(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.LOADINGFORTERM", 0.95);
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

double AmerHullSalvageRater::rateBrokerageForTerm(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.BROKERAGEFORTERM", 1.25);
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

double AmerHullSalvageRater::rateDiscountByAge(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSalvageRater::rateCommissionByAge(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSalvageRater::rateDiscountForTerm(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.DISCOUNTFORTERM", 1.25);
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

double AmerHullSalvageRater::rateLevyByAge(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.LEVYBYAGE", 0.85);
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

double AmerHullSalvageRater::rateExcessForPeril(const AmerHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SALVAGE.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
