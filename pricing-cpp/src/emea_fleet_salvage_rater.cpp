// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetSalvageRater::EmeaFleetSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet salvage");
    }
}

double EmeaFleetSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetSalvageRater::baseRate(const EmeaFleetSalvageInput& in) const {
    const double rate = lookup("EMEA_FLEET_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetSalvageRater::validate(const EmeaFleetSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaFleetSalvageRater::rateBrokerageByRoute(const EmeaFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SALVAGE.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSalvageRater::rateSurchargeByRoute(const EmeaFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SALVAGE.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSalvageRater::rateLevyForTerm(const EmeaFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SALVAGE.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSalvageRater::rateSurchargeForPeril(const EmeaFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SALVAGE.SURCHARGEFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSalvageRater::rateCommissionByAge(const EmeaFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SALVAGE.COMMISSIONBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
