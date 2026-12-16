// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullShipmentRater::ApacHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull shipment");
    }
}

double ApacHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullShipmentRater::baseRate(const ApacHullShipmentInput& in) const {
    const double rate = lookup("APAC_HULL_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullShipmentRater::validate(const ApacHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacHullShipmentRater::rateLevyForPeril(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullShipmentRater::rateLoadingByRoute(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullShipmentRater::rateBrokerageForTerm(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.BROKERAGEFORTERM", 1.00);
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

double ApacHullShipmentRater::rateSurchargeForPeril(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.SURCHARGEFORPERIL", 1.00);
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

double ApacHullShipmentRater::rateExcessByRoute(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullShipmentRater::rateBrokerageForPeril(const ApacHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SHIPMENT.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
