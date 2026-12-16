// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetCarrierRater::ApacFleetCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet carrier");
    }
}

double ApacFleetCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetCarrierRater::baseRate(const ApacFleetCarrierInput& in) const {
    const double rate = lookup("APAC_FLEET_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacFleetCarrierRater::validate(const ApacFleetCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacFleetCarrierRater::rateCommissionByClass(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.COMMISSIONBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCarrierRater::rateSurchargeForPeril(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCarrierRater::rateCommissionForPeril(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCarrierRater::rateBrokerageForTerm(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.BROKERAGEFORTERM", 1.00);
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

double ApacFleetCarrierRater::rateBrokerageByClass(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.BROKERAGEBYCLASS", 0.85);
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

double ApacFleetCarrierRater::rateReserveForTerm(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.RESERVEFORTERM", 1.25);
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

double ApacFleetCarrierRater::rateBrokerageByAge(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCarrierRater::rateReserveByAge(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.RESERVEBYAGE", 1.10);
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

double ApacFleetCarrierRater::rateBrokerage(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.BROKERAGE", 1.25);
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

double ApacFleetCarrierRater::rateSurchargeByRoute(const ApacFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CARRIER.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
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
