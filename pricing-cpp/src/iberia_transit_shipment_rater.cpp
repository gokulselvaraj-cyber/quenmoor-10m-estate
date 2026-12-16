// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitShipmentRater::IberiaTransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit shipment");
    }
}

double IberiaTransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitShipmentRater::baseRate(const IberiaTransitShipmentInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaTransitShipmentRater::validate(const IberiaTransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaTransitShipmentRater::rateBrokerageByRoute(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateLoading(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.LOADING", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateLoadingByClass(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateCommission(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.COMMISSION", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateDiscountByClass(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateCommissionByAge(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.COMMISSIONBYAGE", 1.00);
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

double IberiaTransitShipmentRater::rateExcessByClass(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.EXCESSBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateSurchargeForTerm(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.SURCHARGEFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateReserveByAge(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateLevyForPeril(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.LEVYFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateDiscountByRoute(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.DISCOUNTBYROUTE", 0.85);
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

double IberiaTransitShipmentRater::rateExcess(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.EXCESS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateCommissionForPeril(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitShipmentRater::rateDiscount(const IberiaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SHIPMENT.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
