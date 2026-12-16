// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullShipmentRater::GulfHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull shipment");
    }
}

double GulfHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullShipmentRater::baseRate(const GulfHullShipmentInput& in) const {
    const double rate = lookup("GULF_HULL_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfHullShipmentRater::validate(const GulfHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfHullShipmentRater::rateLevyByClass(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.LEVYBYCLASS", 1.10);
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

double GulfHullShipmentRater::rateSurchargeByRoute(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.SURCHARGEBYROUTE", 1.10);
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

double GulfHullShipmentRater::rateLevyByRoute(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.LEVYBYROUTE", 1.10);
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

double GulfHullShipmentRater::rateExcessByRoute(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateCommissionForTerm(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.COMMISSIONFORTERM", 1.00);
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

double GulfHullShipmentRater::rateBrokerageByRoute(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateDiscountByAge(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateDiscountByClass(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateSurcharge(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.SURCHARGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateReserveForTerm(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.RESERVEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateDiscountByRoute(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.DISCOUNTBYROUTE", 1.10);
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

double GulfHullShipmentRater::rateExcessByClass(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateDiscountForPeril(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullShipmentRater::rateExcessByAge(const GulfHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SHIPMENT.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
