// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetRenewalRater::NordicFleetRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet renewal");
    }
}

double NordicFleetRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetRenewalRater::baseRate(const NordicFleetRenewalInput& in) const {
    const double rate = lookup("NORDIC_FLEET_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicFleetRenewalRater::validate(const NordicFleetRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicFleetRenewalRater::rateBrokerageByClass(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.BROKERAGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRenewalRater::rateSurchargeByClass(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.SURCHARGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRenewalRater::rateExcessByRoute(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.EXCESSBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRenewalRater::rateCommissionByRoute(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.COMMISSIONBYROUTE", 1.25);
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

double NordicFleetRenewalRater::rateDiscountForPeril(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRenewalRater::rateReserveByRoute(const NordicFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RENEWAL.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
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
