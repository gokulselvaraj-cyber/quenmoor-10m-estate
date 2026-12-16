// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceShipmentRater::ApacReinsuranceShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance shipment");
    }
}

double ApacReinsuranceShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceShipmentRater::baseRate(const ApacReinsuranceShipmentInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceShipmentRater::validate(const ApacReinsuranceShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacReinsuranceShipmentRater::rateExcess(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.EXCESS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateDiscountForTerm(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateLevyByRoute(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.LEVYBYROUTE", 0.95);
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

double ApacReinsuranceShipmentRater::rateDiscountForPeril(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateLevyForPeril(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateLoadingByClass(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.LOADINGBYCLASS", 1.10);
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

double ApacReinsuranceShipmentRater::rateCommissionByAge(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateBrokerageByClass(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.BROKERAGEBYCLASS", 1.00);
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

double ApacReinsuranceShipmentRater::rateCommission(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.COMMISSION", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceShipmentRater::rateLevyForTerm(const ApacReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SHIPMENT.LEVYFORTERM", 0.85);
    if (in.container_count > 25000000) {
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
