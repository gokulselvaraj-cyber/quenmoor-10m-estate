// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitShipmentRater::ApacTransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit shipment");
    }
}

double ApacTransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitShipmentRater::baseRate(const ApacTransitShipmentInput& in) const {
    const double rate = lookup("APAC_TRANSIT_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitShipmentRater::validate(const ApacTransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacTransitShipmentRater::rateCommission(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.COMMISSION", 1.10);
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

double ApacTransitShipmentRater::rateSurchargeForTerm(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitShipmentRater::rateLoadingForTerm(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.LOADINGFORTERM", 1.00);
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

double ApacTransitShipmentRater::rateBrokerage(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.BROKERAGE", 1.25);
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

double ApacTransitShipmentRater::rateSurchargeForPeril(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.SURCHARGEFORPERIL", 0.95);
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

double ApacTransitShipmentRater::rateLoading(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.LOADING", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitShipmentRater::rateDiscountForTerm(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.DISCOUNTFORTERM", 1.25);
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

double ApacTransitShipmentRater::rateLevy(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.LEVY", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitShipmentRater::rateBrokerageForTerm(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.BROKERAGEFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitShipmentRater::rateSurchargeByAge(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.SURCHARGEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitShipmentRater::rateBrokerageByClass(const ApacTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SHIPMENT.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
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
