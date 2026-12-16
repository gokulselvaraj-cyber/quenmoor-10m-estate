// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetShipmentRater::ApacFleetShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet shipment");
    }
}

double ApacFleetShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetShipmentRater::baseRate(const ApacFleetShipmentInput& in) const {
    const double rate = lookup("APAC_FLEET_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetShipmentRater::validate(const ApacFleetShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacFleetShipmentRater::rateDiscountForPeril(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateBrokerage(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.BROKERAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateReserveByRoute(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateReserve(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.RESERVE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateSurcharge(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.SURCHARGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateDiscountByClass(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateLevyForPeril(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateBrokerageByRoute(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.BROKERAGEBYROUTE", 0.95);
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

double ApacFleetShipmentRater::rateLoadingForTerm(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateSurchargeByRoute(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateBrokerageForPeril(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetShipmentRater::rateExcess(const ApacFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SHIPMENT.EXCESS", 1.00);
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

}  // namespace qnm::pricing
