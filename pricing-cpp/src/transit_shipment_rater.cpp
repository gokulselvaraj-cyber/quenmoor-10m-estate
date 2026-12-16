// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitShipmentRater::TransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit shipment");
    }
}

double TransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitShipmentRater::baseRate(const TransitShipmentInput& in) const {
    const double rate = lookup("TRANSIT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> TransitShipmentRater::validate(const TransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double TransitShipmentRater::rateLoadingByClass(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.LOADINGBYCLASS", 1.25);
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

double TransitShipmentRater::rateExcessByRoute(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.EXCESSBYROUTE", 1.00);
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

double TransitShipmentRater::rateLevyForTerm(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.LEVYFORTERM", 1.00);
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

double TransitShipmentRater::rateDiscountByRoute(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.DISCOUNTBYROUTE", 1.25);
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

double TransitShipmentRater::rateSurchargeByAge(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.SURCHARGEBYAGE", 0.85);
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

double TransitShipmentRater::rateExcessForTerm(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitShipmentRater::rateCommissionForTerm(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.COMMISSIONFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitShipmentRater::rateBrokerageForPeril(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.BROKERAGEFORPERIL", 1.00);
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

double TransitShipmentRater::rateBrokerageByAge(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.BROKERAGEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitShipmentRater::rateLevyByAge(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.LEVYBYAGE", 1.00);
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

double TransitShipmentRater::rateDiscountForPeril(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.DISCOUNTFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitShipmentRater::rateLevyByRoute(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.LEVYBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitShipmentRater::rateReserveByAge(const TransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SHIPMENT.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
