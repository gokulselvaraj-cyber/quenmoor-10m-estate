// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullSalvageRater::NordicHullSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull salvage");
    }
}

double NordicHullSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullSalvageRater::baseRate(const NordicHullSalvageInput& in) const {
    const double rate = lookup("NORDIC_HULL_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullSalvageRater::validate(const NordicHullSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicHullSalvageRater::rateReserveForPeril(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.RESERVEFORPERIL", 1.00);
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

double NordicHullSalvageRater::rateBrokerageForTerm(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.BROKERAGEFORTERM", 1.25);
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

double NordicHullSalvageRater::rateSurchargeByRoute(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.SURCHARGEBYROUTE", 0.85);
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

double NordicHullSalvageRater::rateLoadingForTerm(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.LOADINGFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSalvageRater::rateSurchargeForTerm(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.SURCHARGEFORTERM", 1.10);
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

double NordicHullSalvageRater::rateBrokerageForPeril(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSalvageRater::rateLoadingByAge(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.LOADINGBYAGE", 0.95);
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

double NordicHullSalvageRater::rateLoading(const NordicHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SALVAGE.LOADING", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
