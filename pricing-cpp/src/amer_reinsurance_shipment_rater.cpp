// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceShipmentRater::AmerReinsuranceShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance shipment");
    }
}

double AmerReinsuranceShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceShipmentRater::baseRate(const AmerReinsuranceShipmentInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceShipmentRater::validate(const AmerReinsuranceShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerReinsuranceShipmentRater::rateLevy(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.LEVY", 0.95);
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

double AmerReinsuranceShipmentRater::rateSurchargeByAge(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.SURCHARGEBYAGE", 0.85);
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

double AmerReinsuranceShipmentRater::rateBrokerageForTerm(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.BROKERAGEFORTERM", 1.25);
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

double AmerReinsuranceShipmentRater::rateExcessForTerm(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.EXCESSFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceShipmentRater::rateDiscount(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.DISCOUNT", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceShipmentRater::rateDiscountForTerm(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceShipmentRater::rateLevyForTerm(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.LEVYFORTERM", 1.25);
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

double AmerReinsuranceShipmentRater::rateBrokerage(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.BROKERAGE", 0.85);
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

double AmerReinsuranceShipmentRater::rateLoadingByClass(const AmerReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SHIPMENT.LOADINGBYCLASS", 0.95);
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
