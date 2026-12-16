// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetVesselRater::ApacFleetVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet vessel");
    }
}

double ApacFleetVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetVesselRater::baseRate(const ApacFleetVesselInput& in) const {
    const double rate = lookup("APAC_FLEET_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacFleetVesselRater::validate(const ApacFleetVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacFleetVesselRater::rateLoading(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.LOADING", 0.85);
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

double ApacFleetVesselRater::rateBrokerage(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.BROKERAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateExcess(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.EXCESS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateBrokerageForTerm(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.BROKERAGEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateCommissionByAge(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateReserveByClass(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateSurchargeByClass(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.SURCHARGEBYCLASS", 1.10);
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

double ApacFleetVesselRater::rateLoadingForTerm(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetVesselRater::rateBrokerageByRoute(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.BROKERAGEBYROUTE", 0.85);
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

double ApacFleetVesselRater::rateReserveForTerm(const ApacFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_VESSEL.RESERVEFORTERM", 1.10);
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

}  // namespace qnm::pricing
