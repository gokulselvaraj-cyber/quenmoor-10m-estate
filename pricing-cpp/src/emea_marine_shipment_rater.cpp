// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineShipmentRater::EmeaMarineShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine shipment");
    }
}

double EmeaMarineShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineShipmentRater::baseRate(const EmeaMarineShipmentInput& in) const {
    const double rate = lookup("EMEA_MARINE_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaMarineShipmentRater::validate(const EmeaMarineShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaMarineShipmentRater::rateLevyForTerm(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.LEVYFORTERM", 1.10);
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

double EmeaMarineShipmentRater::rateSurchargeByClass(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineShipmentRater::rateSurchargeByRoute(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.SURCHARGEBYROUTE", 1.25);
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

double EmeaMarineShipmentRater::rateLoadingByAge(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineShipmentRater::rateReserve(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.RESERVE", 0.95);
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

double EmeaMarineShipmentRater::rateCommissionForPeril(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.COMMISSIONFORPERIL", 0.85);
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

double EmeaMarineShipmentRater::rateExcessForTerm(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.EXCESSFORTERM", 0.85);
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

double EmeaMarineShipmentRater::rateCommissionByRoute(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.COMMISSIONBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineShipmentRater::rateCommissionByClass(const EmeaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SHIPMENT.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
