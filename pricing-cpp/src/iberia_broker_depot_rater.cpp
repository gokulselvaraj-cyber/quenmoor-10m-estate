// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerDepotRater::IberiaBrokerDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker depot");
    }
}

double IberiaBrokerDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerDepotRater::baseRate(const IberiaBrokerDepotInput& in) const {
    const double rate = lookup("IBERIA_BROKER_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaBrokerDepotRater::validate(const IberiaBrokerDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaBrokerDepotRater::rateCommissionByRoute(const IberiaBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEPOT.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerDepotRater::rateBrokerageByAge(const IberiaBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEPOT.BROKERAGEBYAGE", 0.95);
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

double IberiaBrokerDepotRater::rateSurchargeByRoute(const IberiaBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEPOT.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerDepotRater::rateExcessByClass(const IberiaBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEPOT.EXCESSBYCLASS", 1.10);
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

double IberiaBrokerDepotRater::rateCommissionForTerm(const IberiaBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEPOT.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
