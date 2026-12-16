// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectShipmentRater::EmeaProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project shipment");
    }
}

double EmeaProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectShipmentRater::baseRate(const EmeaProjectShipmentInput& in) const {
    const double rate = lookup("EMEA_PROJECT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaProjectShipmentRater::validate(const EmeaProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaProjectShipmentRater::rateExcessByClass(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectShipmentRater::rateReserveForTerm(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectShipmentRater::rateReserveForPeril(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.RESERVEFORPERIL", 1.00);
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

double EmeaProjectShipmentRater::rateLoadingByAge(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.LOADINGBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectShipmentRater::rateDiscountByRoute(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.DISCOUNTBYROUTE", 1.00);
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

double EmeaProjectShipmentRater::rateCommissionByClass(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.COMMISSIONBYCLASS", 1.00);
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

double EmeaProjectShipmentRater::rateSurchargeByRoute(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectShipmentRater::rateDiscountForTerm(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectShipmentRater::rateBrokerageByRoute(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.BROKERAGEBYROUTE", 1.25);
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

double EmeaProjectShipmentRater::rateSurcharge(const EmeaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SHIPMENT.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
