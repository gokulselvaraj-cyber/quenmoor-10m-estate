// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityShipmentRater::EmeaLiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability shipment");
    }
}

double EmeaLiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityShipmentRater::baseRate(const EmeaLiabilityShipmentInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityShipmentRater::validate(const EmeaLiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaLiabilityShipmentRater::rateSurcharge(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.SURCHARGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateBrokerageByRoute(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateCommissionForTerm(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateReserveByAge(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.RESERVEBYAGE", 1.25);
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

double EmeaLiabilityShipmentRater::rateDiscountByClass(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.DISCOUNTBYCLASS", 1.25);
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

double EmeaLiabilityShipmentRater::rateLevy(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.LEVY", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateLoadingForTerm(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.LOADINGFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateExcess(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.EXCESS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityShipmentRater::rateExcessByClass(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.EXCESSBYCLASS", 0.95);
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

double EmeaLiabilityShipmentRater::rateReserveByRoute(const EmeaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SHIPMENT.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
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
