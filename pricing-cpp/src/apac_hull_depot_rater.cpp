// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullDepotRater::ApacHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull depot");
    }
}

double ApacHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullDepotRater::baseRate(const ApacHullDepotInput& in) const {
    const double rate = lookup("APAC_HULL_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullDepotRater::validate(const ApacHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacHullDepotRater::rateLevy(const ApacHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DEPOT.LEVY", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDepotRater::rateDiscountByRoute(const ApacHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DEPOT.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDepotRater::rateCommissionForPeril(const ApacHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DEPOT.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDepotRater::rateBrokerageByClass(const ApacHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DEPOT.BROKERAGEBYCLASS", 0.85);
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

double ApacHullDepotRater::rateSurchargeForPeril(const ApacHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DEPOT.SURCHARGEFORPERIL", 1.00);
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
