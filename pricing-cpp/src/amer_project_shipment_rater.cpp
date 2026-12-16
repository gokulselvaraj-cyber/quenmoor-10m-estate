// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectShipmentRater::AmerProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project shipment");
    }
}

double AmerProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectShipmentRater::baseRate(const AmerProjectShipmentInput& in) const {
    const double rate = lookup("AMER_PROJECT_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerProjectShipmentRater::validate(const AmerProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerProjectShipmentRater::rateSurchargeForPeril(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.SURCHARGEFORPERIL", 0.95);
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

double AmerProjectShipmentRater::rateLoadingByAge(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectShipmentRater::rateDiscountByClass(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.DISCOUNTBYCLASS", 1.00);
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

double AmerProjectShipmentRater::rateExcessForTerm(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.EXCESSFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectShipmentRater::rateLevyByClass(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.LEVYBYCLASS", 0.95);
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

double AmerProjectShipmentRater::rateBrokerageByAge(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.BROKERAGEBYAGE", 1.25);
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

double AmerProjectShipmentRater::rateDiscount(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.DISCOUNT", 0.85);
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

double AmerProjectShipmentRater::rateExcess(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.EXCESS", 1.00);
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

double AmerProjectShipmentRater::rateReserveForPeril(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.RESERVEFORPERIL", 1.10);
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

double AmerProjectShipmentRater::rateReserveByAge(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectShipmentRater::rateCommissionByClass(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.COMMISSIONBYCLASS", 0.95);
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

double AmerProjectShipmentRater::rateReserveByClass(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.RESERVEBYCLASS", 1.10);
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

double AmerProjectShipmentRater::rateDiscountForTerm(const AmerProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SHIPMENT.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
