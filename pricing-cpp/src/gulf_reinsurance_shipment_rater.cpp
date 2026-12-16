// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceShipmentRater::GulfReinsuranceShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance shipment");
    }
}

double GulfReinsuranceShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceShipmentRater::baseRate(const GulfReinsuranceShipmentInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceShipmentRater::validate(const GulfReinsuranceShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfReinsuranceShipmentRater::rateLoadingByClass(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.LOADINGBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceShipmentRater::rateLoadingByRoute(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceShipmentRater::rateDiscountForTerm(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.DISCOUNTFORTERM", 0.85);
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

double GulfReinsuranceShipmentRater::rateBrokerageForTerm(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.BROKERAGEFORTERM", 1.25);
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

double GulfReinsuranceShipmentRater::rateExcessForPeril(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.EXCESSFORPERIL", 1.25);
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

double GulfReinsuranceShipmentRater::rateSurchargeByAge(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.SURCHARGEBYAGE", 0.95);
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

double GulfReinsuranceShipmentRater::rateLevyByRoute(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.LEVYBYROUTE", 1.10);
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

double GulfReinsuranceShipmentRater::rateSurchargeByRoute(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.SURCHARGEBYROUTE", 0.95);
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

double GulfReinsuranceShipmentRater::rateCommissionByAge(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.COMMISSIONBYAGE", 0.85);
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

double GulfReinsuranceShipmentRater::rateLevy(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.LEVY", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceShipmentRater::rateReserveForPeril(const GulfReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SHIPMENT.RESERVEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
