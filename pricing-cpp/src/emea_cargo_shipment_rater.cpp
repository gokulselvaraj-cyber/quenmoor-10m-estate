// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoShipmentRater::EmeaCargoShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo shipment");
    }
}

double EmeaCargoShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoShipmentRater::baseRate(const EmeaCargoShipmentInput& in) const {
    const double rate = lookup("EMEA_CARGO_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaCargoShipmentRater::validate(const EmeaCargoShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaCargoShipmentRater::rateSurchargeForPeril(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateDiscountByRoute(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateBrokerageByRoute(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateExcessByRoute(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateReserveByAge(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.RESERVEBYAGE", 1.00);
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

double EmeaCargoShipmentRater::rateDiscountByAge(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateLoadingByRoute(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.LOADINGBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateLevyByRoute(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.LEVYBYROUTE", 0.95);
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

double EmeaCargoShipmentRater::rateBrokerage(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.BROKERAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateCommissionForTerm(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.COMMISSIONFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoShipmentRater::rateExcess(const EmeaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SHIPMENT.EXCESS", 0.95);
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

}  // namespace qnm::pricing
