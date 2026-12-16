// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoShipmentRater::AmerCargoShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo shipment");
    }
}

double AmerCargoShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoShipmentRater::baseRate(const AmerCargoShipmentInput& in) const {
    const double rate = lookup("AMER_CARGO_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoShipmentRater::validate(const AmerCargoShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerCargoShipmentRater::rateSurcharge(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.SURCHARGE", 1.00);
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

double AmerCargoShipmentRater::rateLoadingForPeril(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.LOADINGFORPERIL", 1.10);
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

double AmerCargoShipmentRater::rateReserveForPeril(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.RESERVEFORPERIL", 1.00);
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

double AmerCargoShipmentRater::rateLevyByClass(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.LEVYBYCLASS", 0.95);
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

double AmerCargoShipmentRater::rateBrokerageForTerm(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoShipmentRater::rateDiscount(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.DISCOUNT", 0.85);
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

double AmerCargoShipmentRater::rateCommissionByClass(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.COMMISSIONBYCLASS", 0.85);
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

double AmerCargoShipmentRater::rateBrokerageByClass(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.BROKERAGEBYCLASS", 1.00);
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

double AmerCargoShipmentRater::rateLoadingByAge(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.LOADINGBYAGE", 0.85);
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

double AmerCargoShipmentRater::rateDiscountByClass(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.DISCOUNTBYCLASS", 1.25);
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

double AmerCargoShipmentRater::rateReserveByClass(const AmerCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SHIPMENT.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
